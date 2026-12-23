/* fn_80138000 (0x18C): puts the map's "roof" panels on the tiles of a rectangle (proposed name:
 * MapModel::ApplyRoofPanels). Does nothing for a map without a roof panel file. For every tile of
 * (x0, y0)-(x1, y1) it writes the panel's terrain and its four corner heights to the battle map, and with `both`
 * also to the map's second height layer. fn_80137BC8 loads the whole map from the same kind of files. */
#include "game/rL_80133EB4/map3d.h"

/* One entry of a panel file; the index file holds one panel number per tile. */
struct Panel {
    s16 h[4];             /* 0x0: corner heights */
    const char* terrain;  /* 0x8 */
};

/* The battle map; only the fields written here (whole layout: rH_80112B48/map.h). */
struct BattleMap {
    u8 pad0[0x100D];
    u8 ter[0x1000];       /* 0x0100D: terrain, 64x64 */
    u8 pad200D[0x15422 - 0x200D];
    s16 hgt[0x4000];      /* 0x15422: 4 corner heights per tile */
    u8 pad1D422[0x1D42C - 0x1D422];
    s16 hgt2[0x4000];     /* 0x1D42C: second height layer */
};

extern "C" {
extern const char lbl_803694D4[];  /* this file's strings: +0x13B roof panel file, +0x148 roof index file */
extern BattleMap lbl_803EC898;
extern void fn_80290DDC(char*, const char*, ...);  /* sprintf */
extern int fn_80076F54(char*);                     /* does the file exist */
extern void* fn_80077064(char*);                   /* file data */
extern u8 fn_8011D1E4(const char*);                /* terrain number of a name */

static inline void SetHeight(s8 x, s8 y, int corner, s16 h, int both) {
    lbl_803EC898.hgt[(x + y * 64) * 4 + corner] = h;
    if (both) lbl_803EC898.hgt2[(x + y * 64) * 4 + corner] = h;
}

#pragma use_lmw_stmw on
void fn_80138000(MapModel* mm, int x0, int y0, int x1, int y1, int both) {
    char path[0x40];
    fn_80290DDC(path, lbl_803694D4 + 0x13B, mm->name);
    if (fn_80076F54(path)) {
        Panel* panels = (Panel*)fn_80077064(path);
        fn_80290DDC(path, lbl_803694D4 + 0x148, mm->name);
        u16* ids = (u16*)fn_80077064(path);
        for (; y0 <= y1; y0++) {
            u16* id = &ids[x0 + y0 * mm->x4c];
            for (int x = x0; x <= x1; x++) {
                Panel* p = &panels[*id++];
                lbl_803EC898.ter[(s8)x + (s8)y0 * 64] = fn_8011D1E4(p->terrain);
                /* the unsigned counter keeps the corner offset out of strength reduction */
                for (u32 k = 0; k < 4; k++) SetHeight(x, y0, k, p->h[k], both);
            }
        }
    }
}
}
