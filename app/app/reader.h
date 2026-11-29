#ifndef READER_H
#define READER_H

#include <stdlib.h>

size_t read_line(char *buffer, size_t capacity, bool leave_full_buffer_unterminated);

#endif