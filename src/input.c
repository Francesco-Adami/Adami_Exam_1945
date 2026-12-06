#include "input.h"

#include "raylib.h"

PlayerInput input_poll(void)
{
    PlayerInput input = {0};

    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
    {
        input.move_x += 1.0f;
    }
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
    {
        input.move_x -= 1.0f;
    }
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
    {
        input.move_y += 1.0f;
    }
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
    {
        input.move_y -= 1.0f;
    }

    input.shoot = IsKeyDown(KEY_SPACE);
    input.confirm = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE);
    input.pause = IsKeyPressed(KEY_P);

    return input;
}
