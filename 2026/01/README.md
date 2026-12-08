# 01

My understanding of C is that it will not protect you. If you read from past the end of an array or increase an integer past its max value, C will keep plowing ahead into Undefined Behavior.

Zig is a language that tries to protect you, but, as Joran Dirk Greef says, you don't build a safe house from safe bricks. TigerStyle is a set of practices for writing code that prioritizes safety, performance, and developer experience in any language, though it's particularly well suited to Zig.

To appreciate this latter point, I am exploring writing TigerStyle in C. This begins with the compiler, which can be configured to provide some of the safety checks that Zig provides out-of-the-box.

### Makefile

- `solve` is the default target, i.e. the file I want `make` to build when I run `make` with no arguments.
  - It depends on `main.c` _and_ the `Makefile` itself, so changing the compiler flags will also cause `make` to rebuild `solve`.
- `CC = clang` explicitly sets `$(CC)` to Clang.
  - By default `make` uses `cc`
  - On my machine `cc` is already Apple Clang (`cc --version`).
  - On Linux it's usually GCC.
- `COMMON_FLAGS` are shared by `solve` and `release`.
  - `\` splits long variable definitions across multiple lines.
  - `CFLAGS` is the conventional variable for the flags to pass into the C compiler.
- `$< -o $@` expands to `main.c -o solve`.
  - `$<` is the first prerequisite (`main.c`).
    - Prerequisites are the files that the target depends on.
  - `$@` is the target (`solve`).
- `release` builds `solve` with optimizations (`-O2`), traps on UB (`-fsanitize-trap=undefined`), and zeroes uninitialized stack variables (`-ftrivial-auto-var-init=zero`).
  - Run with `make release`.
- `clean` deletes the compiled `solve` binary and debug symbols.
- `.PHONY` tells `make` that `release` and `clean` are "action" names rather than files to look for on disk.
  - E.g. `make clean` still runs even if a file named `clean` exists.
- `make -Bn` prints the command even if `solve` is up to date.
  - `-B` tells `make` to rebuild.
  - `-n` prints what it would run without actually running it.
- Indentantion must be literal tab characters, not spaces.

### Compiler Flags

#### Compile-Time Checks

- `-std=c17` selects the C17 standard.
  - I used `-std=c99` in kilo, but the AI suggested C17.
- `-Werror` turns compiler warnings into errors, so that you can't ignore them.
- `-Wall` doesn't enable _all_ warnings (as it name might suggest), but it enables a set of common warnings
- `-Wextra` enables some more warnings, and is almost always used in conjunction with `-Wall`.
- `-Wpedantic` rejects non-standard extensions, e.g. code that Clang accepts but may not be portable.
- `-Wconversion` warns about implicit type conversions that may change a value.
  - In Clang, `-Wconversion` (which also enables `-Wsign-conversion`) forces you to cast explicitly.
  - E.g. prevents assigning `uint64_t` into a `uint16_t` (losing upper bits) or converting a negative `int` into a unsigned `int`.
- `-Wdouble-promotion` warns about implicit promotions from float to double.
- `-Wshadow` warns about variable shadowing, e.g. a local variable with the same name as a global variable.
- `-Wswitch-enum` forces every `switch` on `enum` to handle _all_ variants, even if you have a `default` branch.
- `-Wundef` catches typos in `#if` and `#elif` preprocessor directives.
  - E.g. if you write `#if ENABLE_LOGGING` and misspell the macro name, C silently treats undefined macros as 0.
- `-Wimplicit-fallthrough` Catches missing `break`; statements between `case` blocks in a `switch`.
- `-fno-omit-frame-pointer` ensures the optimizer doesn't repurpose the frame pointer register, so that the debugger can unwind the stack and print a backtrace.

#### Runtime Checks

- `-fsanitize=address` (ASan) instruments memory accesses to catch buffer overflows, use-after-free, out-of-bounds stack/heap reads, and memory leaks at runtime.
- `-fsanitize=undefined` (UBSan) turns silent Undefined Behavior (signed integer overflow, bit-shifting by too much, misaligned pointers, null pointer dereferences) into runtime failures.
  - `-fno-sanitize-recover=undefined` prints a message and exits immediately
  - `-fsanitize-trap=undefined` prints nothing and triggers a CPU trap (`Trace/BPT trap` or `Illegal instruction`)
    - Use for debugging, because it lands the debugger on the line of code that caused the failure.
- `-ftrivial-auto-var-init=zero` deterministically initializes uninitialized local variables to zero.
  - Acts as a runtime safety net since the compiler will warn about reading uninitialized variables.

#### Debugging

- `-g` embeds debug symbols (file names, lines numbers, variable names) so the debugger can match the compiled code back to lines in `main.c`.
  - `*.dSYM` contains the debug symbols, which can be used with `lldb`
    - Only on macOS. On Linux, the debug symbols are embedded in the binary itself.
- `-O0` Optimization level 0 disables optimizations so that the compiled code matches the source code more closely.

### `clang-format`

- I'm just trying to get a feel for what canonical C looks like.

### `#define`

- Creates a compile time constant.
- Can't be typed directly, but it can be cast into a type
  - e.g. `#define INPUT_BUFFER_BYTE_SIZE ((size_t)8)`

### Assertions

- Assertions are used for developer experience, not for runtime error handling.
- They should only fail if the programmer made a mistake, otherwise use a conditional.
- If you can't think of what to put in an `else` branch in an `if` statement, perhaps an assertion can go there.
- Problems with `assert()` from `assert.h`:
  - Assertions can be disabled by defining `NDEBUG` before including `assert.h`, e.g. `#define NDEBUG` or `gcc -DNDEBUG ...`. **Don't do this!**
  - Standard `assert()` calls `fprintf(stderr, ...)` and `abort()`.
    - Printing can take locks or allocate memory while your program is already broken.
    - `abort()` lands the debugger several stack frames deep inside `libc` instead of on your failing line.
- `#define ASSERT(c)  while (!(c)) __builtin_trap()` a custom assertion macro to avoid the problems with `assert()`.
  - `__builtin_trap()` is a compiler intrinsic that emits a single CPU trap instruction
  - `while` avoids a dangling-`else` problem
    - If we defined `#define assert(c) if (!(c)) __builtin_trap()`, `if(x) ASSERT(y); else ...` would expand so the `else` would be associated with the `if` in the macro instead of the `if(x)` statement.
  - Because `while(!(c))` has no `break`, it can never exit if `c` is `false`, the compiler knows that the code after the `ASSERT()` is unreachable, and can optimize accordingly.
    - E.g., every line after `ASSERT(x > 0);` can be optimized to assume `x > 0`.

### Zero Initialization

- Tiger Style says to not rely on default initialization
  - `int x;` is uninitialized, but `int x = 0;` is initialized to zero.
  - `char buffer[8];` is uninitialized, but `char buffer[8] = {0};` is initialized to zero.

### `size_t` vs `uint64_t`/`uint32_t` vs `int`

- `size_t` is the type of the result of `sizeof`, and is used for sizes and counts.
  - It is an unsigned integer type, so it can never be negative.
  - It is guaranteed to be able to hold the size of any object in memory.
  - It is usually 64 bits on a 64-bit machine, and 32 bits on a 32-bit machine.
- `uint64_t` and `uint32_t` are fixed width unsigned integer types.
  - They are guaranteed to be 64 bits and 32 bits, respectively, on any machine.
  - They are defined in `stdint.h`.
  - These are used for business logic, e.g. the size of a file, or the number of elves.
- `int` is a signed integer type, and is usually 32 bits on a 64-bit machine.
  - This is considered legacy and should only be used for C APIs that require it.

### Signed Integers

- `int64_t` and `int32_t` are fixed width signed integer types.
  - They have the same properties as the unsigned versions, but are used **differences** or **deltas**.
  - Signed underflow is Undefined Behavior.
  - Perfering signed integers halves your bounds checking.

### Paired Assertions

- `assert()` statements can act as an exact pair to `if` statements.
  - When an `if` branch handles a specific case, its `else` branch should explicitly assert the inverted invariant.


### MacOS Allocator
- `malloc: nano zone abandoned due to inability to reserve vm space`
- macOS's system malloc tries to reserve a specific virtual memory region for small allocations ("nano zone"), but ASan (`-fsanitize=address`) already claimed that address space for its shadow memory.
- Can be disabled by setting the envvar: `export MallocNanoZone=0`