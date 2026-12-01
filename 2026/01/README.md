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
