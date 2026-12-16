#ifndef BUFFER_H
#define BUFFER_H

#include <stdlib.h>

typedef struct GapBuffer {
    size_t size;
    size_t capacity;
    size_t gap_start;
    size_t gap_end;
    char *arr;
} GapBuffer;


GapBuffer create_buffer(size_t buffer_capacity);
void destroy_buffer(GapBuffer *buffer);
void _gap_buffer_grow(GapBuffer *buffer);
void gap_buffer_insert(GapBuffer *buffer, char ch);
void gap_buffer_delete(GapBuffer *buffer);
void move_gap(GapBuffer *buffer, size_t new_gap_start);

#endif