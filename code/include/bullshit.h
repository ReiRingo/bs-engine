#ifndef BULLSHIT_H
#define BULLSHIT_H

/* --- includes --- */
#include <stdlib.h>
#include "raylib.h"

/* --- defines --- */
#define IS_EVEN(n) (((n) & 1) == 0)

#ifndef ENTITY_SIZE
#define ENTITY_SIZE 500
#endif

#ifndef SPRPOOL_SIZE
#define SPRPOOL_SIZE 500
#endif

/* --- enumeration types --- */
enum
{
    ROOMF_AVAILABLE = 1
};

enum
{
    FONTF_AVAILABLE = 1
};

enum
{
    ENTITYF_AVAILABLE = 1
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

struct bsEntityPool
{
    float x[ENTITY_SIZE];
    float y[ENTITY_SIZE];
    int spriteId[ENTITY_SIZE];
    unsigned int flags[ENTITY_SIZE];
    bsCreateFn createFunction[ENTITY_SIZE];
    bsStepFn stepFunction[ENTITY_SIZE];
    bsStepFn drawFunction[ENTITY_SIZE];
};

/* --- global variables --- */
Color bsInternalDrawColour = WHITE;
unsigned char bsInternalDrawAlpha = 255;

unsigned int internalCurrentRoomSize[2] =
{
    640u,
    480u
};

struct bsEntityPool bsInternalEntityPool = {0};
int bsInternalEntityPoolCursor = 0;

Texture2D bsInternalSpritePool[SPRPOOL_SIZE] = {0};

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

static inline Texture2D *bsSpritePoolGet(int index)
{
    if (index < 0 || index >= SPRPOOL_SIZE)
    {
        return NULL;
    }

    if (IsTextureValid(bsInternalSpritePool[index]))
    {
        return &bsInternalSpritePool[index];
    }

    return NULL;
}

static inline bool bsEntityIsAvailable(int entitySlot)
{
    if (entitySlot < 0 || entitySlot >= ENTITY_SIZE)
    {
        return false;
    }

    return bsInternalEntityPool.flags[entitySlot] & ENTITYF_AVAILABLE;
}

static inline Vector2 bsEntityGetPosition(int entitySlot)
{
    if (entitySlot < 0 || entitySlot >= ENTITY_SIZE)
    {
        return (Vector2){0.0f, 0.0f};
    }

    return (Vector2){bsInternalEntityPool.x[entitySlot], bsInternalEntityPool.y[entitySlot]};
}

static inline int bsEntityGetSpriteId(int entitySlot)
{
    if (entitySlot < 0 || entitySlot >= ENTITY_SIZE)
    {
        return -1;
    }

    return bsInternalEntityPool.spriteId[entitySlot];
}

void bsInternalAutoDraw(int entitySlot, float deltaTime)
{
    if (entitySlot < 0 || entitySlot >= ENTITY_SIZE)
    {
        return;
    }

    Vector2 entPos = bsEntityGetPosition(entitySlot);
    int entSprId = bsEntityGetSpriteId(entitySlot);
    
    if (entSprId >= 0 && entSprId < SPRPOOL_SIZE)
    {
        Texture2D *entSpr = bsSpritePoolGet(entSprId);

        if (entSpr)
        {
            DrawTexture(*entSpr, (int)entPos.x, (int)entPos.y, WHITE);
        }
    }
}

static inline void bsEntityPoolInit(void)
{
    for (int i = 0; i < ENTITY_SIZE; i += 1)
    {
        bsInternalEntityPool.spriteId[i] = -1;
        bsInternalEntityPool.drawFunction[i] = &bsInternalAutoDraw;
    }
}

#endif /* BULLSHIT_H */