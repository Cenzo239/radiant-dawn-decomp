/* fn_80136E74 (0x8B0): build the display list of the map's grid lines (names guessed). A work buffer gets one edge mask
 * per tile, 0 when its terrain has flag 1 or no movement class can enter it. The right and bottom edges are always set
 * (6); the left (1) and top (8) ones only at the border of the map, next to a tile without lines or where the heights
 * differ, so that no line is drawn twice. Every mask then becomes one line strip, recorded into a 0x40000-byte buffer
 * and copied into a block of the final size.
 * Shape: the buffer is indexed x + y * 0x80 and the map is read directly through the global, so the walking pointers,
 * the row offsets, the map address and the constants 0 and 6 are compiler temporaries, coloured before the own locals
 * and the parameter (r22). A draft with all of them named had the parameter in r31. The height calls get the address
 * with `mr` only because an earlier block already read a field through it. Both walks share one x/y pair, which
 * colours the second walk's x and y before `b` and the first walk's after it. */
#include "game/rL_80133EB4/types.h"
#pragma use_lmw_stmw off

struct Terrain {
    u8 pad0[7];
    u8 flags;     /* 0x07 */
    u8 pad8[0x14 - 8];
    s8 cost[23];  /* 0x14 per movement class, negative when it cannot enter */
};
struct TerrainRef {
    u8 pad0[8];
    Terrain* data; /* 0x08 */
};
struct Map {
    u8 pad0[8];
    s8 x0, y0, x1, y1; /* 0x08 playable bounds */
    u8 padc[0x15867 - 0xC];
};
struct MapModel {
    u8 pad0[0xBC];
    void* gridList;   /* 0xBC */
    u32 gridListSize; /* 0xC0 */
};

extern "C" {
extern Map lbl_803EC898;
extern char lbl_803694D4[]; /* string pool; the allocation name is at +0x103 */
extern void* fn_80078D9C(int, char*, int);
extern void* fn_80078CCC(u32, char*, int);
extern void fn_80078E24(void*);
extern TerrainRef* fn_801181E8(Map*, s8, s8);
extern f32 fn_801146A8(Map*, s8, s8, int); /* corner height: 0 top left, 1 top right, 2 bottom left, 3 bottom right */
extern void DCInvalidateRange(void*, u32);
extern void DCFlushRange(void*, u32);
extern void fn_803079FC(void*, u32); /* GXBeginDisplayList */
extern u32 fn_80307AAC(void);        /* GXEndDisplayList */
extern void fn_80304314(int, int, int); /* GXBegin */
extern void* memcpy(void*, const void*, u32);

static inline void Pos(int x, int z, f32 y) {
    volatile f32* fifo = (volatile f32*)0xCC008000;
    *fifo = (f32)x;
    *fifo = (f32)z;
    *fifo = y;
}
static inline s16 Cost(Terrain* t, int cls) {
    s8 c = t->cost[cls];
    return c < 0 ? 0x7FFF : c;
}

#define EDGES b[x + y * 0x80]
#define HEIGHT(x, y, corner) fn_801146A8(&lbl_803EC898, x, y, corner)

void fn_80136E74(MapModel* mm) {
    u8* b = (u8*)fn_80078D9C(-0x4000, lbl_803694D4 + 0x103, 0);
    int x, y;
    for (y = lbl_803EC898.y0; y < lbl_803EC898.y1; y++) {
        for (x = lbl_803EC898.x0; x < lbl_803EC898.x1; x++) {
            EDGES = 0;
            Terrain* t = fn_801181E8(&lbl_803EC898, x, y)->data;
            if (t->flags & 1) continue;
            for (int cls = 0; cls < 23; cls++) {
                if (Cost(t, cls) != 0x7FFF) goto passable;
            }
            continue;
        passable:
            EDGES = 6;
            if (x == lbl_803EC898.x0) {
                EDGES |= 1;
            } else if (b[x + y * 0x80 - 1] == 0) {
                EDGES |= 1;
            } else {
                f32 d0 = HEIGHT(x, y, 0) - HEIGHT(x - 1, y, 1);
                f32 d1 = HEIGHT(x, y, 2) - HEIGHT(x - 1, y, 3);
                if (d0 * d0 + d1 * d1 >= 0.01f) EDGES |= 1;
            }
            if (y == lbl_803EC898.y0) {
                EDGES |= 8;
            } else if (b[x + y * 0x80 - 0x80] == 0) {
                EDGES |= 8;
            } else {
                f32 d0 = HEIGHT(x, y, 0) - HEIGHT(x, y - 1, 2);
                f32 d1 = HEIGHT(x, y, 1) - HEIGHT(x, y - 1, 3);
                if (d0 * d0 + d1 * d1 >= 0.01f) EDGES |= 8;
            }
        }
    }
    u8* list = (u8*)fn_80078D9C(-0x40000, lbl_803694D4 + 0x103, 0);
    DCInvalidateRange(list, 0x40000);
    fn_803079FC(list, 0x40000);
    for (y = lbl_803EC898.y0; y < lbl_803EC898.y1; y++) {
        for (x = lbl_803EC898.x0; x < lbl_803EC898.x1; x++) {
            if (EDGES == 0) continue;
            switch (EDGES) {
            case 6:
                fn_80304314(0xB0, 0, 3);
                Pos(x + 1, y, HEIGHT(x, y, 1));
                Pos(x + 1, y + 1, HEIGHT(x, y, 3));
                Pos(x, y + 1, HEIGHT(x, y, 2));
                break;
            case 7:
                fn_80304314(0xB0, 0, 4);
                Pos(x + 1, y, HEIGHT(x, y, 1));
                Pos(x + 1, y + 1, HEIGHT(x, y, 3));
                Pos(x, y + 1, HEIGHT(x, y, 2));
                Pos(x, y, HEIGHT(x, y, 0));
                break;
            case 14:
                fn_80304314(0xB0, 0, 4);
                Pos(x, y, HEIGHT(x, y, 0));
                Pos(x + 1, y, HEIGHT(x, y, 1));
                Pos(x + 1, y + 1, HEIGHT(x, y, 3));
                Pos(x, y + 1, HEIGHT(x, y, 2));
                break;
            case 15:
                fn_80304314(0xB0, 0, 5);
                Pos(x, y, HEIGHT(x, y, 0));
                Pos(x + 1, y, HEIGHT(x, y, 1));
                Pos(x + 1, y + 1, HEIGHT(x, y, 3));
                Pos(x, y + 1, HEIGHT(x, y, 2));
                Pos(x, y, HEIGHT(x, y, 0));
                break;
            }
        }
    }
    u32 size = fn_80307AAC();
    if (mm->gridList) {
        fn_80078E24(mm->gridList);
        mm->gridList = 0;
    }
    mm->gridList = fn_80078CCC(size, lbl_803694D4 + 0x103, 0);
    mm->gridListSize = size;
    DCFlushRange(mm->gridList, size);
    memcpy(mm->gridList, list, size);
    DCFlushRange(mm->gridList, size);
    fn_80078E24(list);
    fn_80078E24(b);
}
}
