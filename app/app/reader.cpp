#include "reader.h"

#include <unistd.h>

size_t read_line(char *buffer, size_t capacity, bool leave_full_buffer_unterminated) {
    size_t length = 0;
    char ch;
    while (read(STDIN_FILENO, &ch, 1) == 1 && ch != '\n') {
        if (length < capacity) buffer[length++] = ch;
    }

    // exploit helper
    if (!leave_full_buffer_unterminated) {
        buffer[length] = '\0';
    }
    return length;
}