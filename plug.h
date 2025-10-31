#ifndef PLUG_H
#define PLUG_H

#include "raylib.h"

typedef struct {
    Color color;
} Plug;

typedef void (*plug_init_t)(Plug *plug);
typedef void (*plug_update_t)(Plug *plug);

void plug_init_imp(Plug *plug);
void plug_update_imp(Plug *plug);

#endif
