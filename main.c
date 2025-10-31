#include "raylib.h"
#include "hotreload.h"
#include "plug.h"
#include <stdio.h>

int main(void)
{
    Plug plug = {0};
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 600, "Hot Reload Demo");

    if (!reload_libplug()) {
        fprintf(stderr, "Initial plugin load failed\n");
        return 1;
    }

    if (plug_init)
        plug_init(&plug);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        if (IsKeyPressed(KEY_R))
        {
            printf("Reloading plugin...\n");
            if (reload_libplug()) {
                if (plug_init)
                    plug_init(&plug);
            } else {
                fprintf(stderr, "Plugin reload failed\n");
            }
        }

        if (plug_update)
            plug_update(&plug);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
