#include <assert.h>
#include <stdio.h>
#include "../include/buffer.h"


void test_create_and_destroy_buffer() {
    GapBuffer gap_buffer = create_buffer(5);
    assert(gap_buffer.gap_start == 0);
    assert(gap_buffer.gap_end == 4);
    assert(gap_buffer.arr != NULL);
    destroy_buffer(&gap_buffer);
}


void test_gap_buffer_grow() {
    GapBuffer gap_buffer = create_buffer(4);
    _gap_buffer_grow(&gap_buffer);
    assert(gap_buffer.gap_start == 0);
    assert(gap_buffer.gap_end == 7);
    assert(gap_buffer.arr != NULL);
}

void test_gap_buffer_insert_one_char() {
    GapBuffer gap_buffer = create_buffer(4);
    gap_buffer_insert(&gap_buffer, 'c');
    assert(gap_buffer.gap_start == 1);
    assert(gap_buffer.gap_end == 3);
    assert(gap_buffer.arr != NULL);
    assert(gap_buffer.arr[0] == 'c');
    assert(gap_buffer.size == 1);
    destroy_buffer(&gap_buffer);
}

void test_gap_buffer_insert_multiple_char() {
    GapBuffer gap_buffer = create_buffer(4);
    gap_buffer_insert(&gap_buffer, 'c');
    gap_buffer_insert(&gap_buffer, 'h');
    gap_buffer_insert(&gap_buffer, 'a');
    gap_buffer_insert(&gap_buffer, 'o');
    assert(gap_buffer.gap_start == 4);
    assert(gap_buffer.gap_end == 7);
    assert(gap_buffer.arr != NULL);
    assert(gap_buffer.arr[0] == 'c');
    assert(gap_buffer.arr[1] == 'h');
    assert(gap_buffer.arr[2] == 'a');
    assert(gap_buffer.arr[3] == 'o');
    assert(gap_buffer.size == 4);
    destroy_buffer(&gap_buffer);
}

void test_gap_buffer_delete_one_char() {
    GapBuffer gap_buffer = create_buffer(4);
    gap_buffer_insert(&gap_buffer, 'c');
    gap_buffer_delete(&gap_buffer);
    assert(gap_buffer.gap_start == 0);
    assert(gap_buffer.gap_end == 3);
    assert(gap_buffer.arr != NULL);
    assert(gap_buffer.size == 0);
    destroy_buffer(&gap_buffer);
}

void test_gap_buffer_delete_multiple_char() {
    GapBuffer gap_buffer = create_buffer(4);
    gap_buffer_insert(&gap_buffer, 'c');
    gap_buffer_insert(&gap_buffer, 'h');
    gap_buffer_insert(&gap_buffer, 'a');
    gap_buffer_delete(&gap_buffer);
    gap_buffer_delete(&gap_buffer);
    assert(gap_buffer.gap_start == 1);
    assert(gap_buffer.gap_end == 3);
    assert(gap_buffer.arr != NULL);
    assert(gap_buffer.arr[0] == 'c');
    assert(gap_buffer.size == 1);
    destroy_buffer(&gap_buffer);
}

void test_move_gap_left() {
    GapBuffer gap_buffer = create_buffer(8);
    gap_buffer_insert(&gap_buffer, 'c');
    gap_buffer_insert(&gap_buffer, 'h');
    gap_buffer_insert(&gap_buffer, 'a');
    gap_buffer_insert(&gap_buffer, 'o');
    gap_buffer_insert(&gap_buffer, 'y');
    assert(gap_buffer.gap_start == 5);
    assert(gap_buffer.gap_end == 7);
    assert(gap_buffer.arr != NULL);
    assert(gap_buffer.arr[0] == 'c');
    assert(gap_buffer.arr[1] == 'h');
    assert(gap_buffer.arr[2] == 'a');
    assert(gap_buffer.arr[3] == 'o');
    assert(gap_buffer.arr[4] == 'y');
    assert(gap_buffer.size == 5);
    move_gap(&gap_buffer, 2);
    assert(gap_buffer.gap_start == 2);
    assert(gap_buffer.gap_end == 4);
    assert(gap_buffer.arr[0] == 'c');
    assert(gap_buffer.arr[1] == 'h');
    assert(gap_buffer.arr[5] == 'a');
    assert(gap_buffer.arr[6] == 'o');
    assert(gap_buffer.arr[7] == 'y');
    assert(gap_buffer.size == 5);
    destroy_buffer(&gap_buffer);
}

void test_move_gap_to_start() {
    GapBuffer gap_buffer = create_buffer(8);
    gap_buffer_insert(&gap_buffer, 'c');
    gap_buffer_insert(&gap_buffer, 'h');
    gap_buffer_insert(&gap_buffer, 'a');
    gap_buffer_insert(&gap_buffer, 'o');
    gap_buffer_insert(&gap_buffer, 'y');
    assert(gap_buffer.gap_start == 5);
    assert(gap_buffer.gap_end == 7);
    assert(gap_buffer.arr != NULL);
    assert(gap_buffer.arr[0] == 'c');
    assert(gap_buffer.arr[1] == 'h');
    assert(gap_buffer.arr[2] == 'a');
    assert(gap_buffer.arr[3] == 'o');
    assert(gap_buffer.arr[4] == 'y');
    assert(gap_buffer.size == 5);
    move_gap(&gap_buffer, 0);
    assert(gap_buffer.gap_start == 0);
    assert(gap_buffer.gap_end == 2);
    assert(gap_buffer.arr[3] == 'c');
    assert(gap_buffer.arr[4] == 'h');
    assert(gap_buffer.arr[5] == 'a');
    assert(gap_buffer.arr[6] == 'o');
    assert(gap_buffer.arr[7] == 'y');
    assert(gap_buffer.size == 5);
    destroy_buffer(&gap_buffer);
}

void test_move_gap_right() {
    GapBuffer gap_buffer = create_buffer(8);
    gap_buffer.gap_start = 2;
    gap_buffer.gap_end = 4;
    gap_buffer.arr[0] = 'c';
    gap_buffer.arr[1] = 'h';
    gap_buffer.arr[5] = 'a';
    gap_buffer.arr[6] = 'o';
    gap_buffer.arr[7] = 'y';
    gap_buffer.size = 5;
    move_gap(&gap_buffer, 4);
    assert(gap_buffer.gap_start == 4);
    assert(gap_buffer.gap_end == 6);
    assert(gap_buffer.arr[0] == 'c');
    assert(gap_buffer.arr[1] == 'h');
    assert(gap_buffer.arr[2] == 'a');
    assert(gap_buffer.arr[3] == 'o');
    assert(gap_buffer.arr[7] == 'y');
    assert(gap_buffer.size == 5);
    destroy_buffer(&gap_buffer);
}

void test_move_gap_to_end() {
    GapBuffer gap_buffer = create_buffer(8);
    gap_buffer.gap_start = 2;
    gap_buffer.gap_end = 4;
    gap_buffer.arr[0] = 'c';
    gap_buffer.arr[1] = 'h';
    gap_buffer.arr[5] = 'a';
    gap_buffer.arr[6] = 'o';
    gap_buffer.arr[7] = 'y';
    gap_buffer.size = 5;
    move_gap(&gap_buffer, 5);
    assert(gap_buffer.gap_start == 5);
    assert(gap_buffer.gap_end == 7);
    assert(gap_buffer.arr[0] == 'c');
    assert(gap_buffer.arr[1] == 'h');
    assert(gap_buffer.arr[2] == 'a');
    assert(gap_buffer.arr[3] == 'o');
    assert(gap_buffer.arr[4] == 'y');
    assert(gap_buffer.size == 5);
    destroy_buffer(&gap_buffer);
}

int main(int argc, char const *argv[])
{
    test_create_and_destroy_buffer();
    test_gap_buffer_grow();
    test_gap_buffer_insert_one_char();
    test_gap_buffer_insert_multiple_char();
    test_gap_buffer_delete_one_char();
    test_gap_buffer_delete_multiple_char();
    test_move_gap_left();
    test_move_gap_to_start();
    test_move_gap_right();
    test_move_gap_to_end();
    return 0;
}
