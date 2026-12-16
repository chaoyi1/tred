#include "cursor.h"

void draw_cursor(int char_height, float char_width, Vector2 cursor_screen_position, Color cursor_colour) {
    Vector2 cursor_size = {.x = char_width, .y = (float) char_height};
    DrawRectangleV(cursor_screen_position, cursor_size, cursor_colour);
    return; 
}