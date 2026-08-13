(code_coverage)=

# Code Coverage and MC/DC in LLVM-libc

LLVM-libc provides native support for generating statement, branch, and Modified Condition / Decision Coverage (MC/DC) reports locally. 

Because LLVM-libc unit tests execute in a hermetic freestanding environment (`-nostdlib`, `-ffreestanding`), profiling counter buffers are allocated via `SYS_mmap` and written to disk directly via Linux kernel system calls (`SYS_open`, `SYS_write`), completely eliminating dependencies on a hosted C standard library.

---

## Types of Coverage Supported

1. **Statement and Branch Coverage:**  
   Tracks executed lines and verifies whether conditional branches took both true and false paths. Minimal runtime overhead (~3 minutes).
2. **Modified Condition / Decision Coverage (MC/DC):**  
   Safety-critical coverage (mandated by DO-178C Level A and ISO 26262 ASIL-D) verifying that each atomic boolean condition within compound expressions (such as `if (A || B)`) independently affects the decision outcome.

---

## Prerequisites

* **Compiler:** Clang 18+ (Clang 21+ required for MC/DC support).
* **LLVM Profiling Utilities:** `llvm-profdata` and `llvm-cov` matching the Clang version.
* **Build System:** CMake 3.28+ and Ninja.

---

## CMake Configuration

Configure LLVM-libc as a standalone runtime build using `-S runtimes`.

### Option A: Standard Statement & Branch Coverage

```bash
cmake -G Ninja -S runtimes -B build-cov \
  -DCMAKE_C_COMPILER=clang \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_BUILD_TYPE=Debug \
  -DLLVM_ENABLE_RUNTIMES=libc \
  -DLLVM_LIBC_FULL_BUILD=ON \
  -DLLVM_LIBC_ENABLE_COVERAGE=ON \
  -DLIBC_TEST_UNIT_TEST_ONLY=ON \
  -DLIBC_TEST_SKIP_DEATH_TESTS=ON
```

### Option B: MC/DC Coverage (Statement, Branch & Boolean Conditions)

Add `-DLIBC_ENABLE_MCDC=ON` to instrument boolean decisions:

```bash
cmake -G Ninja -S runtimes -B build-cov \
  -DCMAKE_C_COMPILER=clang \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DCMAKE_BUILD_TYPE=Debug \
  -DLLVM_ENABLE_RUNTIMES=libc \
  -DLLVM_LIBC_FULL_BUILD=ON \
  -DLLVM_LIBC_ENABLE_COVERAGE=ON \
  -DLIBC_ENABLE_MCDC=ON \
  -DLIBC_TEST_UNIT_TEST_ONLY=ON \
  -DLIBC_TEST_SKIP_DEATH_TESTS=ON
```

---

## Workflow 1: Single-Target Coverage (Fast Iteration)

When modifying a single function (e.g. `libc/src/string/memchr.cpp`), you can compile, run, and view its coverage in seconds.

### 1. Build and Run the Targeted Unit Test
```bash
# Clean previous profiles
rm -f build-cov/libc_cov_*.profraw build-cov/libc_test.profdata

# Build and execute the unit test
ninja -C build-cov libc.test.src.string.memchr_test.__unit__
```
*(The test binary automatically writes `build-cov/libc_cov_<pid>.profraw` via direct Linux syscalls).*

### 2. Merge the Profile
```bash
llvm-profdata merge -sparse build-cov/libc_cov_*.profraw -o build-cov/libc_test.profdata
```

### 3. View Coverage in the Terminal

**For MC/DC Truth Tables & Branch Counts:**
```bash
llvm-cov show ./build-cov/libc/test/src/string/libc.test.src.string.memchr_test.__unit__.__build__ \
  -instr-profile=build-cov/libc_test.profdata \
  --show-mcdc \
  --show-branches=count \
  libc/src/string/memchr.cpp
```

**For Standard Statement & Branch Coverage:**
```bash
llvm-cov show ./build-cov/libc/test/src/string/libc.test.src.string.memchr_test.__unit__.__build__ \
  -instr-profile=build-cov/libc_test.profdata \
  --show-branches=count \
  libc/src/string/memchr.cpp
```

---

## Workflow 2: Evaluating Pull Request Patch Diffs

To evaluate line and MC/DC coverage specifically on lines modified in your git working tree:

### 1. Export JSON Coverage & Generate Diff
```bash
# 1. Export coverage to JSON
llvm-cov export ./build-cov/libc/test/src/string/libc.test.src.string.memchr_test.__unit__.__build__ \
  -instr-profile=build-cov/libc_test.profdata > build-cov/coverage.json

# 2. Generate unified diff against base commit
git diff origin/main HEAD > build-cov/patch.diff

# 3. Run the in-tree patch analyzer
python3 libc/utils/coverage/patch_report.py build-cov/patch.diff build-cov/coverage.json
```

### 2. Understanding Tri-State Diff Highlighting
The patch analyzer outputs an annotated diff:
* `+` **(Green):** Line was executed, and all boolean decisions on that line are 100% verified.
* `!` **(Orange/Yellow):** Line was executed, but contains unverified boolean sub-conditions (`// [PARTIAL MC/DC: C1 unverified]`).
* `-` **(Red):** Line was never executed (`// [MISSED]`).

---

## Workflow 3: Full Codebase Coverage & HTML Dashboard

To measure coverage across the entire LLVM-libc library:

### 1. Run All Unit Tests
```bash
# Clean previous counters
rm -f build-cov/libc_cov_*.profraw build-cov/libc_full.profdata

# Run all unit tests with fault-tolerance
ninja -k 0 -C build-cov check-libc-unit-tests || true
```

### 2. Merge All Profile Counters
```bash
llvm-profdata merge -sparse build-cov/libc_cov_*.profraw -o build-cov/libc_full.profdata
```

### 3. Generate Interactive HTML Dashboard
```bash
# Collect all test executables
TEST_BINARIES=$(find build-cov/libc/test -type f -executable -name "*__build__" | sed 's/^/-object=/')
FIRST_BIN=$(echo "$TEST_BINARIES" | head -n 1 | sed 's/^-object=//')
OTHER_BINS=$(echo "$TEST_BINARIES" | tail -n +2)

# Generate HTML report
llvm-cov show \
  -format=html \
  -output-dir=coverage_html \
  -instr-profile=build-cov/libc_full.profdata \
  "$FIRST_BIN" $OTHER_BINS \
  --show-directory-coverage \
  --show-branches=count \
  --show-mcdc \
  --show-mcdc-summary \
  -ignore-filename-regex=".*(test|utils).*"

# View in browser
xdg-open coverage_html/index.html
```

### 4. Print Full Subsystem Summary Table
```bash
llvm-cov export \
  -format=text \
  -instr-profile=build-cov/libc_full.profdata \
  "$FIRST_BIN" $OTHER_BINS \
  -ignore-filename-regex=".*(test|utils).*" > build-cov/coverage.json

python3 libc/utils/coverage/full_report.py build-cov/coverage.json
```

---

## Understanding MC/DC Diagnostics

When running with `--show-mcdc`, `llvm-cov` prints truth tables for compound boolean expressions:

```
   19|    517|  if (c < 0 || c > 255)
  ------------------
  |  Executed MC/DC Test Vectors:
  |     C1, C2    Result
  |  1 { F,  F  = F      }
  |  2 { T,  -  = T      }
  |
  |  C1-Pair: covered: (1,2)
  |  C2-Pair: not covered
  |  MC/DC Coverage for Decision: 50.00%
  ------------------
```

### How to Resolve "not covered" Diagnostics:
* **`C1-Pair: covered: (1,2)`:** Condition 1 (`c < 0`) is fully verified because test vector 1 evaluates it as False and test vector 2 evaluates it as True, directly flipping the decision outcome.
* **`C2-Pair: not covered`:** Condition 2 (`c > 255`) was never evaluated as True independently while $C_1$ was False.
* **Action Required:** Add a unit test with `c = 256` to satisfy $C_2 = \text{True}$.
