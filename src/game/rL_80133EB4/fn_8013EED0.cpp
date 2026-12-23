/* fn_8013EED0 (0x268): draw callback queued by fn_8013F13C: the movement and attack range tiles over the map (names
 * guessed). Tiles in sight are drawn first; the ones the fog of war hides follow in a second pass with another blend
 * mode, when there are any.
 * Shape: the grids are flat arrays indexed x + y * 0x40 with s8 loop variables and read directly through the global,
 * so the walking pointers, the row offsets and the hoisted addresses are all compiler temporaries. With only the two
 * walking pointers as named locals the parameter is coloured first (r31 instead of r23, 60 words differ); a named map
 * or table pointer, or grid[y][x], gives code of another size. */
#include "game/rL_80133EB4/types.h"
#pragma use_lmw_stmw off

struct RangeProc {
    u8 pad0[0x34];
    f32 size; /* 0x34 grows from 0 to 1 while the range opens */
};
struct C4 { u8 r, g, b, a; };
struct Map {
    int w;
    int h;
    u8 pad8[0x200D - 8];
    u8 sight[0x40 * 0x40];              /* 0x200D 0 in the fog of war */
    u8 pad300d[0x710E - 0x300D];
    s16 cost[0x40 * 0x40];              /* 0x710E movement cost, negative out of reach */
    u8 pad910e[0xD18E - 0x910E];
    u16 attack[0x40 * 0x40];            /* 0xD18E */
    s8 taken[0x40 * 0x40];              /* 0xF18E the tile can be crossed but not entered */
    u8 pad1018e[0x15867 - 0x1018E];
};

extern "C" {
extern Map lbl_803EC898;
extern C4 lbl_803863A8[4][4]; /* corner colours: 1 movement, 2 attack, 3 taken */
extern int fn_80068D74(void);
extern void fn_8013E7FC(void);
extern void fn_8013EA08(s8, s8, C4*, f32);
extern void fn_80021BA4(int, int, int, int);
extern void fn_80011838(int);

#define TILE(grid) lbl_803EC898.grid[x + y * 0x40]

void fn_8013EED0(RangeProc* p) {
    if (fn_80068D74()) {
        BOOL fog = 0;
        fn_8013E7FC();
        for (s8 y = lbl_803EC898.h - 1; y >= 0; y--) {
            for (s8 x = lbl_803EC898.w - 1; x >= 0; x--) {
                if (TILE(sight) == 0) {
                    fog = 1;
                } else if (TILE(taken)) {
                    if (TILE(cost) >= 0) fn_8013EA08(x, y, lbl_803863A8[3], p->size);
                } else if (TILE(cost) >= 0) {
                    fn_8013EA08(x, y, lbl_803863A8[1], p->size);
                } else if (TILE(attack)) {
                    fn_8013EA08(x, y, lbl_803863A8[2], p->size);
                }
            }
        }
        if (fog) {
            fn_80021BA4(1, 4, 5, 0);
            for (s8 y = lbl_803EC898.h - 1; y >= 0; y--) {
                for (s8 x = lbl_803EC898.w - 1; x >= 0; x--) {
                    if (TILE(sight) == 0) {
                        if (TILE(taken)) {
                            if (TILE(cost) >= 0) fn_8013EA08(x, y, lbl_803863A8[3], p->size);
                        } else if (TILE(cost) >= 0) {
                            fn_8013EA08(x, y, lbl_803863A8[1], p->size);
                        } else if (TILE(attack)) {
                            fn_8013EA08(x, y, lbl_803863A8[2], p->size);
                        }
                    }
                }
            }
        }
        fn_80011838(-1);
    }
}
}
