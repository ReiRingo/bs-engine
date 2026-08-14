#ifndef BULLSHIT_H
#define BULLSHIT_H

/* --- includes --- */
#include <stdlib.h>
#include "raylib.h"

/* --- defines --- */
#define IS_EVEN(n) (((n) & 1) == 0)

/* --- enumeration types --- */
enum
{
    ROOMF_AVAILABLE = 1
};

enum
{
    FONTF_AVAILABLE = 1
};

/* --- types --- */
typedef void (*bsStepFn)(int, float);
typedef void (*bsCreateFn)(int);

struct bsRoom
{
    unsigned int flags;
    unsigned int width;
    unsigned int height;
    bsCreateFn creationEvent;
};

struct bsFont
{
    /* I think Raylib 6.0 uses int for sizes instead of size_t */
    int size;
    int flags;
    Font font_idx;
};

/* --- global variables --- */
Color bsInternalDrawColour = WHITE;
unsigned char bsInternalDrawAlpha = 255;

unsigned int internalCurrentRoomSize[2] =
{
    640u,
    480u
};

/* --- functions --- */

static inline bool bsWindowInit(int width, int height, const char *title, int fps)
{
    if (width <= 0 || height <= 0 || !title || fps <= 0)
    {
        return false;
    }

    InitWindow(width, height, title);
    SetTargetFPS(fps);

    return true;
}

static inline void bsWindowEnd(void)
{
    CloseWindow();
}

static inline struct bsRoom bsRoomCreate(unsigned int width, unsigned int height)
{
    struct bsRoom roomInQueue =
    {
        .flags = ROOMF_AVAILABLE,
        .width = width,
        .height = height,
        .creationEvent = NULL
    };

    return roomInQueue;
}

static inline bool bsRoomSetAvailability(struct bsRoom *room, bool toggle)
{
    if (!room)
    {
        return false;
    }

    room->flags = toggle ? room->flags | ROOMF_AVAILABLE : room->flags & ~ROOMF_AVAILABLE;

    return true;
}

static inline bool bsRoomAddCreationEvent(struct bsRoom *room, bsCreateFn function)
{
    if (!room || !function)
    {
        return false;
    }
    
    room->creationEvent = function;

    return true;
}

static inline struct bsFont bsFontCreate(int size, Font font)
{
    struct bsFont fontInQueue =
    {
        .size = size,
        .flags = FONTF_AVAILABLE,
        .font_idx = font
    };

    return fontInQueue;
}

static inline bool bsFontDestroy(struct bsFont *font)
{
    if (!font)
    {
        return false;
    }

    font->flags &= ~FONTF_AVAILABLE;
    
    if (IsFontValid(font->font_idx))
    {
        UnloadFont(font->font_idx);
    }

    return true;
}

#endif /* BULLSHIT_H */