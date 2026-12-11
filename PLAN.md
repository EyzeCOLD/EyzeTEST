# Plan: pytest-like C testing framework

Working name: `EyzeTEST` (placeholder). Goal: maximum automagic — point it at a C
project, it builds, discovers, runs, and reports tests with a pytest-like feel.

## Architecture: two components

### 1. The driver (binary) — build hijack + generated main

The user's project is treated as a black box that has a Makefile or CMake.
The driver never roams folders looking for `.c` files; it harvests objects from
the real build.

```
user runs: EyzeTEST
  1. detect build system        CMakeLists.txt → CMake, else Makefile
  2. build normally, hijacked   Make: CC=<shim>   CMake: -DCMAKE_C_COMPILER_LAUNCHER=<shim>
  3. shim harvests              every .o produced → stash dir (+ main renamed)
  4. discover tests             *_test.c files; test fns found via nm (test_* symbols)
  5. generate main.c            calls each discovered test, plus framework init/report
  6. link                       generated main + harness lib + stash archive + user LDLIBS
  7. run + report               pytest-style output; incremental via mtimes
```

- **Shim**: tiny binary that execs the real compiler, copies each produced
  `.o` to the stash. Renames `main` at compile time by injecting
  `-Dmain=<hash>_main` (hash of output path → multiple mains coexist);
  objects harvested without the shim (e.g. from project-built `.a` archives)
  are localized post-hoc with `objcopy -N main`.
- **Toolchain probe**: a first `make -p`-based pass resolves the project's
  real compiler (so the shim knows what to exec) and its link line
  (`-l`/`-L` flags), before any hijack happens.
- **Fused commands** (compile+link in one recipe, no objects emitted): pass
  the original command through unchanged, then shadow-compile each `.c`
  input into the stash. Mode selectable per invocation via env var
  (`EYZETEST_MODE=harvest-only|faithful`).
- **Test discovery**: `*_test.c` files are compiled against the harvest and
  linked in. Test functions follow a naming convention (`test_foo`), located
  from the object symbol tables — no registration macros required (automagic).
  An `ezt_main`-style explicit registration list is the escape hatch.
- **Generated main**: emitted by the driver each run (order, filtering, selected
  tests), compiled and linked with everything else. The user project's own
  `main` is never entered.
- **Link flags**: harvest the user's link line (`make -n` / CMake link command)
  and append its `-l`/`-L` flags so externals resolve.
- **Incrementality**: stash keyed by output path + mtime; unchanged sources are
  not rebuilt or re-archived.

### 2. The testing library (static lib, `ezt_*` namespace)

Compiled into the test binary alongside the generated main. Provides:

- **Asserts**: `ezt_assert` (fatal, non-fatal variant: `ezt_check`),
  int/str/ptr `*_eq` variants; short `cp_*` aliases acceptable on top.
- **Fixtures**: setup/teardown — per-test and per-suite hooks, both as
  conventional function names (`setup`, `teardown` per file/suite) and optional
  explicit registration.
- **Runner**: test selection/filter by name substring or regex, ordering,
  suite grouping by file.
- **Isolation**: each test runs in a forked child; crashes/timeouts are caught
  and reported as failures without killing the run (pytest's `--forked`
  behavior, on by default).
- **Reporting**: pytest-style progress + failure summaries with file:line and
  captured stdout/stderr per test; machine-readable mode (JSON/TAP) later.
- **Timing + `cp_skip`, `cp_expect_*` sugar** as the library grows.

Namespace everything `ezt_*` to avoid symbol collisions with user code
(theirs win on first-definition; ours are distinctive enough to never collide).

## Key invariants

1. The user's real build runs untouched, once, per invocation — all configure/
   codegen side effects happen normally; we only observe its outputs.
2. The user's `main` never runs during unit tests.
3. No config file required for the basic workflow: convention over configuration
   (`*_test.c`, `test_*` functions), flags only to override.

## Build order (milestones)

1. **M1 — harvest**: shim that intercepts `CC`/launcher, plus the toolchain
   probe pass (`make -p` for compiler + link line). Prove on one Make project
   + one CMake project.
2. **M2 — link**: generated main + user archive + harvested LDLIBS produce a
   runnable binary with user's `main` neutralized (incl. multi-main projects).
3. **M3 — library v0**: assert macros, discovery via `nm`, run + pass/fail
   output, fork isolation, exit code.
4. **M4 — DX**: fixtures, filtering, failure reporting with file:line and
   captured output, incremental rebuilds.
5. **Later**: run user's real `main` as a callable function for smoke tests,
   compile_commands.json introspection, TAP/JSON output, parallelism.

## Compatibility contract

The envelope of supported project shapes, stated so failures can point at the
clause that broke. Assumptions, in order of convention frequency:

1. **Build system**: `make` (GNU) or CMake, invoked as-is; nothing exotic.
2. **Compiler routing**: compilations go through standard variables
   (`$(CC)`, `$(CXX)`, launcher hooks) so the shim can observe them.
3. **Object emission**: the build emits relocatable objects (`.o`) — either
   loose in the tree or inside `.a` archives — for code destined for the
   test binary.
4. **Test conventions**: test code in `*_test.c` files; test functions named
   `test_*`; fixtures via conventional hook names.
5. **Link dependencies**: external libraries appear on a harvestable link line
   (`-l`/`-L` flags); system defaults (`-lm`, `-lpthread`) as fallback.

When a clause breaks, the error must name it and suggest the standard
accommodation (export `CC`, add a target, adjust naming) — never fail silently
or produce a *plausible but wrong* stash. Detectable bad states (invocation
count vs. object count mismatch, unresolved symbols) must be reported as
contract violations, not mysterious link errors. Escape hatches are standard
mechanisms users already know (`CC=`, extra `-f` files, custom targets), not
EyzeTEST-specific config.

## Known risks

- `make` projects that hardcode compilers or recurse with nonstandard vars —
  shim must survive sub-`make` (export CC, don't rely on command line alone).
- LTO-built archives: `objcopy` fallback corrupts slim LTO objects — prefer
  compile-time `-Dmain=` injection.
- Symbol collisions between user objects and harness — mitigated by the
  `ezt_*` namespace and link order.
- Projects whose link line can't be harvested — fall back to common defaults
  (`-lm -lpthread`) and let unresolved-symbol errors guide the user.
