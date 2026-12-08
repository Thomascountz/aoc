#include <stdio.h>
#include <unistd.h>

// clang-format off
#define ASSERT(condition) while (!(condition)) __builtin_trap()
// clang-format on

#define READ_BUFFER_SIZE_BYTES ((size_t)8)

int main(void) {
  char read_buffer[READ_BUFFER_SIZE_BYTES] = {0};
  size_t bytes_read = 0;

  ssize_t read_result = read(STDIN_FILENO, read_buffer, sizeof(read_buffer));

  if (read_result < 0) {
    ASSERT(read_result == -1);
    // error
  } else if (read_result == 0) {
    // eof
  } else {
    ASSERT(read_result > 0);

    bytes_read = (size_t)read_result;
  }

  ASSERT(bytes_read <= READ_BUFFER_SIZE_BYTES);

  for (size_t byte_index = 0; byte_index < bytes_read; byte_index++) {
    char byte = read_buffer[byte_index];

    if (byte != '\n') {
      printf("%c\n", byte);
    } else {
      printf("done.\n");
      break;
    }
  }

  return 0;
}
