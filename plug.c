#include "plug.h"
#include <stdio.h>
#include <math.h>
#include "raylib.h"
#include "rlgl.h"

static Plug *g_plug = NULL;

void plug_init_imp(Plug *plug)
{
    g_plug = plug;
    plug->color = CLITERAL(Color) { 0xFF, 0x00, 0x00, 0xFF} ;
}

static Vector2 pos = {0,0};
static Vector2 size = { 200, 200 };
static Vector2 velocity = { 200, 150 };
void plug_update_imp(Plug *plug) {
    float dt = GetFrameTime();

    pos.x += velocity.x * dt;
    pos.y += velocity.y * dt;

    bool hitCorner = false;

    if (pos.x <= 0) { velocity.x = fabs(velocity.x); }
    if (pos.x + size.x >= GetScreenWidth()) { velocity.x = -fabs(velocity.x); }
    if (pos.y <= 0) { velocity.y = fabs(velocity.y); }
    if (pos.y + size.y >= GetScreenHeight()) { velocity.y = -fabs(velocity.y); }

    if ((pos.x <= 0 || pos.x + size.x >= GetScreenWidth()) &&
        (pos.y <= 0 || pos.y + size.y >= GetScreenHeight())) {
            hitCorner = true;
    }

    Color test_color;
    if (hitCorner) {
        test_color = (Color){ GetRandomValue(50, 255), GetRandomValue(50, 255), GetRandomValue(50, 255), 255 };
    }

    ClearBackground(plug->color);
    DrawRectangleV(pos, size, test_color);
}
