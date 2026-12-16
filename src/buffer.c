#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "buffer.h"


GapBuffer create_buffer(size_t buffer_capacity) {
    if (buffer_capacity == 0) {
        fprintf(stderr, "%s", "Capacity of table cannot be less than or equal to 0.\n");
        exit(1);
    }
    
    GapBuffer buffer;
    char *arr;
    if ((arr = calloc(buffer_capacity, sizeof(*arr))) == NULL) {
        perror("Error from calloc: ");
        exit(1);
    }

    buffer.size = 0;
    buffer.capacity = buffer_capacity;
    buffer.gap_start = 0;
    buffer.gap_end = buffer_capacity - 1;
    buffer.arr = arr;
    return buffer;
}

void destroy_buffer(GapBuffer *buffer) {
    free(buffer->arr);
    return;
}

void _gap_buffer_grow(GapBuffer *buffer) {
    if (buffer->capacity > SIZE_MAX / 2) {
        fprintf(stderr, "%s", "Doubling capacity will exceed SIZE_MAX.\n");
        exit(1);
    }

    size_t new_capacity = 2 * buffer->capacity;
    char *new_arr;
    if ((new_arr =  calloc(new_capacity, 1)) == NULL) {
        perror("Error from calloc: ");
        exit(1);
    }

    for (size_t i = 0; i < buffer->gap_start; i++) {
        new_arr[i] = buffer->arr[i];
    }

    size_t new_gap_end = new_capacity - buffer->capacity + buffer->gap_end;
    for (size_t j = buffer->gap_end + 1; j < buffer->capacity; j++) {
        new_arr[j + buffer->capacity] = buffer->arr[j];
    }

    buffer->capacity = new_capacity;
    buffer->gap_end = new_gap_end;
    free(buffer->arr);
    buffer->arr = new_arr;
    return;
}

void gap_buffer_insert(GapBuffer *buffer, char ch) {
    if (buffer->gap_start == buffer->gap_end) {
        _gap_buffer_grow(buffer);
    }
    buffer->arr[buffer->gap_start] = ch;
    buffer->size += 1;
    buffer->gap_start += 1;
    return;
}

void gap_buffer_delete(GapBuffer *buffer) {
    if (buffer->gap_start == 0) {
        return;
    }

    buffer->size -= 1;
    buffer->gap_start -= 1;
    return;
}

void move_gap(GapBuffer *buffer, size_t new_gap_start) {
    if (buffer->size == 0 || new_gap_start > buffer->size) {
        return;
    }

    size_t gap_length = buffer->gap_end - buffer->gap_start;
    size_t new_gap_end = new_gap_start + gap_length;

    if (new_gap_start < buffer->gap_start) {
        for (size_t i = buffer->gap_start; i > new_gap_start; i--) {
            buffer->arr[i + gap_length] = buffer->arr[i - 1];
        }
    } else {
        for (size_t i = buffer->gap_end + 1; i <= new_gap_end; i++) {
            buffer->arr[i - gap_length - 1] = buffer->arr[i];
        }
    }

    buffer->gap_start = new_gap_start;
    buffer->gap_end = new_gap_end;
    return;
}

