# 01

### Makefile

```make
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g -O0

solve: main.c Makefile
	$(CC) $(CFLAGS) $< -o $@
```

- `solve` is the target, i.e. the file I want `make` to build. 
  - It depends on `main.c` _and_ the `Makefile` itself, so changing the compiler flags will also cause `make` to rebuild `solve`.
- `CFLAGS` is the conventional variable for the flags to pass into the C compiler.
- `$(CC)` is the C compiler. `make` uses `cc` by default, which on my machine is Apple Clang (`cc --version`).
- `$< -o $@` expands to `main.c -o solve`.
  - `$<` is the first prerequisite (`main.c`) 
    - Prerequisites are the files that the target depends on.
  - `$@` is the target (`solve`)
- `make -Bn` prints the command even if `solve` is up to date. 
  - `-B` tells `make` to rebuild
  - `-n` prints what it would run without actually running it

```sh
$ make -Bn
cc -std=c17 -Wall -Wextra -Wpedantic -g -O0 main.c -o solve
```

### Compiler Flags

- `-std=c17` selects the C17 standard. 
  - I used `-std=c99` in kilo, but the AI suggested C17.
- `-Wall` enables a set of common warnings 
- `-Wextra` enables some more.
- `-Wpedantic` warns about extensions to the selected C standard, e.g. code that Clang accepts but isn't standard C17.
- `-g` generates debug info so the debugger can match the compiled code back to lines in `main.c`.
  - `*.dSYM` contains the debug symbols, which can be used with `lldb`
- `-O0` is a capital O followed by a zero, i.e. optimization level 0. 
  - This is the default for Clang and makes it easier to follow the source when stepping through the program.
  - Apple Clang also accepts `--debug` and `--optimize=0` for `-g` and `-O0`, respectively.

### `clang-format`

- I'm just trying to get a feel for what canonical C looks like.

###  `#define`

- Creates a compile time constant.
- Can't be typed directly, but it can be cast into a type
  - e.g. `#define INPUT_BUFFER_BYTE_SIZE ((size_t)8)`

### `assert.h`

- `assert` is used for developer experience, not for runtime error handling.
- They should only fail if the programmer made a mistake, otherwise use a conditional.
- If you can't think of what to put in an `else` branch in an `if` statement, perhaps an `assert` can go there.
- Assertions can be disabled by defining `NDEBUG` before including `assert.h`, e.g. `#define NDEBUG` or `gcc -DNDEBUG ...`. **Don't do this!**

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
  - Signed underflow is undefined behavior.
  - Perfering signed integers halves your bounds checking.

### Paired Assertions

- `assert()` statements can act as an exact pair to `if` statements. 
  - When an `if` branch handles a specific case, its `else` branch should explicitly assert the inverted invariant.