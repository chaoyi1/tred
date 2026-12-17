#include "raylib.h"
#include "buffer.h"
#include "cursor.h"
#include <stdio.h>

int main(int argc, char const *argv[])
{
    // Window
    const int width = 1920;
    const int height = 1080;

    InitWindow(width, height, "teeny tiny editor");

    const Color background_colour = RAYWHITE;


    int font_size = 48; // This height we want the font to be (I assume the unit is pixels)

    Font font = LoadFont("src/ComicMono.ttf");
    Color font_color = BLACK;
    float font_scaling_factor = (float) font_size / (float) font.baseSize;
    float char_width = font_scaling_factor * font.glyphs[0].advanceX;

    GapBuffer gap_buffer = create_buffer(128);

    while (!WindowShouldClose()) {

        if (IsKeyPressed(KEY_BACKSPACE)) {
            gap_buffer_delete(&gap_buffer);
        }

        if (IsKeyPressed(KEY_ENTER)) {
            gap_buffer_insert(&gap_buffer, '\n');
        }

        if (IsKeyPressed(KEY_LEFT)) {
            move_gap(&gap_buffer, gap_buffer.gap_start - 1);
        } else if (IsKeyPressed(KEY_RIGHT)) {
            move_gap(&gap_buffer, gap_buffer.gap_start + 1);
        }

        int ch = GetCharPressed();
        if (ch > 0) {
            gap_buffer_insert(&gap_buffer, (char) ch);
        }

        ClearBackground(background_colour);

        BeginDrawing();

        Vector2 draw_pos = {.x = 0, .y = 0};
        for (size_t i = 0; i < gap_buffer.gap_start; i++) {
            char curr_char = gap_buffer.arr[i];
            if (curr_char == '\n') {
                draw_pos.x = 0;
                draw_pos.y += (float) font_size;
            } else {
                DrawTextCodepoint(font, curr_char, draw_pos, font_size, font_color);
                draw_pos.x += char_width;
            }
        }

        draw_cursor(font_size, char_width, draw_pos, font_color);
        
        for (size_t i = gap_buffer.gap_end + 1; i < gap_buffer.capacity; i++) {
            char curr_char = gap_buffer.arr[i];
            if (curr_char == '\n') {
                draw_pos.x = 0;
                draw_pos.y += (float) font_size;
            } else {
                if (i == gap_buffer.gap_end + 1) {
                    DrawTextCodepoint(font, curr_char, draw_pos, font_size, background_colour);
                } else {
                    DrawTextCodepoint(font, curr_char, draw_pos, font_size, font_color);
                }
                draw_pos.x += char_width;
            }
        }


        EndDrawing();
    }

    CloseWindow();

    return 0;
}
