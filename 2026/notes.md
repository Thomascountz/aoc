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
- Called a preprocessor directive.
- It is copied directly into the source code before compilation.
- Used to define macros.
- Can't be typed directly, but it can be cast into a type
  - e.g. `#define INPUT_BUFFER_BYTE_SIZE ((size_t)8)`

### `#include`

- A preprocessor directive that copies the contents of another file into the source code before compilation.

### `static`

- Functions declared `static` are only visible in the _translation unit_ they are defined in.
  - A translation unit is a single `.c` file after the preprocessor expands all `#include` directives.
  - If a header defines a `static` function, each translation unit that includes it gets its own private definition.
- Variables declared `static` inside a function are initialized once and retain their value between calls to the function.
- A `static` variable at file scope is private to its translation unit.

### `inline`

- `inline` suggests to the compiler that it should replace function calls with the function body to avoid the overhead of a function call.
- My Apple Clang does not warn about an unused `static inline` function defined in an included header. It does warn if I put the same definition directly in the `.c` file.

### Assertions

- Assertions are used for developer experience, not for runtime error handling.
- They should only fail if the programmer made a mistake, otherwise use a conditional.
- E.g. if the parser accepts arbitrary input, it checks whether a byte is a digit. The converter asserts that its caller gave it a digit.
- Problems with `assert()` from `assert.h`:
  - Assertions can be disabled by defining `NDEBUG` before including `assert.h`, e.g. `#define NDEBUG` or `gcc -DNDEBUG ...`. **Don't do this!**
  - Standard `assert()` writes to `stderr` and calls `abort()`.
    - Printing can take locks or allocate memory while your program is already broken.
    - `abort()` lands the debugger several stack frames deep inside `libc` instead of on your failing line.
- `#define ASSERT(c)  while (!(c)) __builtin_trap()` a custom assertion macro to avoid the problems with `assert()`.
  - If the condition is false, `__builtin_trap()` stops the program.
  - `while` avoids a dangling-`else` problem
    - If we defined `#define assert(c) if (!(c)) __builtin_trap()`, `if(x) ASSERT(y); else ...` would expand so the `else` would be associated with the `if` in the macro instead of the `if(x)` statement.
  - If execution continues past `ASSERT(x > 0);`, the check passed. The compiler can assume `x > 0` at that point.

### Zero Initialization

- Tiger Style says to not rely on default initialization
  - `int x;` is uninitialized, but `int x = 0;` is initialized to zero.
  - `char buffer[8];` is uninitialized, but `char buffer[8] = {0};` is initialized to zero.

### `size_t` vs `uint64_t`/`uint32_t`, `int64_t`/`int32_t` vs `int`

- `size_t` is the type of the result of `sizeof`, and is used for sizes and counts.
  - It is an unsigned integer type, so it can never be negative.
  - It is guaranteed to be able to hold the size of any object in memory.
  - It is usually 64 bits on a 64-bit machine, and 32 bits on a 32-bit machine.
- `uint64_t` and `uint32_t` are fixed width unsigned integer types.
  - C17 does not require every implementation to provide these types. Where provided, they are exactly 64 and 32 bits, respectively.
  - They are defined in `stdint.h`.
  - These are used for business logic, e.g. the size of a file, or the number of elves.
- `int64_t` and `int32_t` are fixed width signed integer types.
  - They have the same properties as the unsigned versions, but are used for **differences** or **deltas**.
  - Signed underflow is Undefined Behavior.
- `int` is a signed integer type, and is usually 32 bits on a 64-bit machine.
  - For this project I prefer explicit widths for puzzle values, following TigerStyle.
- "In a number of places, if an `int` can be used to represent a value from `char` or `short` (signed or unsigned), that value is _promoted_ up to `int`. If it doesn’t fit in an `int`, it’s promoted to `unsigned int`." -[https://beej.us/guide/bgc/html/#integer-promotions](https://beej.us/guide/bgc/html/#integer-promotions)
- And as a practical rule of thumb:
  - `int32_t`/`uint32_t` for small bounded math, indices, or widths.
  - `int64_t`/`uint64_t` for puzzle sums, products, and final answers (so you don't overflow 2.1 billion).
  - `size_t` for byte counts and array lengths (sizeof, bytes_read, byte_index), since <unistd.h> and <string.h> use it natively.
  - `int` only where C/POSIX explicitly requires int.

### MacOS Allocator

- `malloc: nano zone abandoned due to inability to reserve vm space`
- macOS's system malloc tries to reserve a specific virtual memory region for small allocations ("nano zone"), but ASan (`-fsanitize=address`) already claimed that address space for its shadow memory.
- Can be disabled by setting the envvar: `export MallocNanoZone=0`
