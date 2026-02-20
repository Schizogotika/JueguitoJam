// games/game_button.c
#include "raylib.h"
#include "../microgame.h"
#include <stdlib.h>

static Rectangle buttonRect;
static bool pressed;
static Color buttonColor;

void init_button(void) {
    // Posición aleatoria, pero dentro de la pantalla (800x450)
    int x = GetRandomValue(100, 700);
    int y = GetRandomValue(100, 350);
    buttonRect = (Rectangle){ x, y, 120, 60 };
    pressed = false;
    buttonColor = BLUE;
}

void update_button(void) {
    Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, buttonRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        pressed = true;
        buttonColor = GREEN;
    }
}

void draw_button(void) {
    DrawRectangleRec(buttonRect, buttonColor);
    DrawRectangleLinesEx(buttonRect, 4, DARKBLUE);
    DrawText("CLICK", buttonRect.x + 20, buttonRect.y + 20, 20, WHITE);
}

bool check_button(void) {
    bool win = pressed;
    pressed = false; // Reset para la próxima vez
    return win;
}