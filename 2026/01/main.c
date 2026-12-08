#include <assert.h>
#include <stdio.h>
#include <unistd.h>

#define INPUT_BUFFER_SIZE_BYTES ((size_t)8)
#define READ_RESULT_EOF ((ssize_t)0)
#define READ_RESULT_ERROR ((ssize_t) - 1)

#define END_OF_LINE ((char)'\n')

int main(void) {
  char read_buffer[INPUT_BUFFER_SIZE_BYTES] = {0};
  ssize_t read_result = read(0, read_buffer, sizeof(read_buffer));
  size_t read_buffer_size_bytes = 0;

  if (read_result < 0) {
    assert(read_result == -1);
    // error
  } else if (read_result == 0) {
    // eof
  } else {
    assert(read_result > 0);

    read_buffer_size_bytes = (size_t)read_result;
  }

  assert(read_buffer_size_bytes <= INPUT_BUFFER_SIZE_BYTES);

  for (size_t i = 0; i < read_buffer_size_bytes; i++) {
    char c = read_buffer[i];

    if (c != END_OF_LINE) {
      printf("%c\n", read_buffer[i]);
    } else {
      break;
      printf("done.\n");
    }
  }

  return 0;
}
