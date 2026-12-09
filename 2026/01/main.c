#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

// clang-format off
#define ASSERT(condition) while (!(condition)) __builtin_trap()
// clang-format on

static uint8_t ascii_char_to_int(char ascii_char) {
  ASSERT(ascii_char >= '0');
  ASSERT(ascii_char <= '9');

  int32_t result = ascii_char - '0';

  ASSERT(result >= 0);
  ASSERT(result <= 9);

  return (uint8_t)result;
}

#define READ_BUFFER_SIZE_BYTES ((size_t)8)

int main(void) {
  char read_buffer[READ_BUFFER_SIZE_BYTES] = {0};

  ssize_t read_result = read(STDIN_FILENO, read_buffer, sizeof(read_buffer));

  size_t byte_count_read = 0;
  if (read_result < 0) {
    ASSERT(read_result == -1);
    // error
  } else if (read_result == 0) {
    // eof
  } else {
    ASSERT(read_result > 0);

    byte_count_read = (size_t)read_result;
  }
  ASSERT(byte_count_read <= READ_BUFFER_SIZE_BYTES);

  for (size_t byte_index = 0; byte_index < byte_count_read; byte_index++) {
    char byte = read_buffer[byte_index];

    if (byte != '\n') {
      uint8_t integer_value = ascii_char_to_int(byte);
      printf("%d\n", integer_value);
    } else {
      printf("done.\n");
      break;
    }
  }

  return 0;
}
