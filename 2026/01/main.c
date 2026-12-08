#include <stdio.h>
#include <unistd.h>

// clang-format off
#define ASSERT(cond) while (!(cond)) __builtin_trap()
// clang-format on

#define INPUT_BUFFER_SIZE_BYTES ((size_t)8)

int main(void) {
  char read_buffer[INPUT_BUFFER_SIZE_BYTES] = {0};
  ssize_t read_result = read(STDIN_FILENO, read_buffer, sizeof(read_buffer));
  size_t read_buffer_size_bytes = 0;

  if (read_result < 0) {
    ASSERT(read_result == -1);
    // error
  } else if (read_result == 0) {
    // eof
  } else {
    ASSERT(read_result > 0);

    read_buffer_size_bytes = (size_t)read_result;
  }

  ASSERT(read_buffer_size_bytes <= INPUT_BUFFER_SIZE_BYTES);

  for (size_t i = 0; i < read_buffer_size_bytes; i++) {
    char c = read_buffer[i];

    if (c != '\n') {
      printf("%c\n", c);
    } else {
      printf("done.\n");
      break;
    }
  }

  return 0;
}
