CC = clang

COMMON_FLAGS = -std=c17 -fno-omit-frame-pointer \
               -Wall -Wextra -Wpedantic -Werror \
               -Wconversion -Wdouble-promotion -Wshadow -Wswitch-enum \
               -Wstrict-prototypes -Wmissing-prototypes -Wundef -Wimplicit-fallthrough

DEBUG_FLAGS   = -g -O0 -fsanitize=undefined,address -fno-sanitize-recover=undefined
RELEASE_FLAGS = -g -O2 -fsanitize=undefined -fsanitize-trap=undefined -ftrivial-auto-var-init=zero

CFLAGS = $(COMMON_FLAGS) $(DEBUG_FLAGS)

solve: main.c Makefile
	$(CC) $(CFLAGS) $< -o $@

.PHONY: release clean

release: main.c Makefile
	$(CC) $(COMMON_FLAGS) $(RELEASE_FLAGS) $< -o solve

clean:
	rm -rf solve solve.dSYM
