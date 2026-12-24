/* fn_801A6BFC: collects the units on the map into the groups of each side, and links the lines of the windows for the
   cursor. */
#include "game/rF_8017F400/u_801A4068.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D22C) */
extern "C" {
typedef struct Unit {
    u8 pad0[0xEC]; void* xEC; u8 padF0[4]; u8* xF4; u8 padF8[5]; u8 xFD; u8 padFE[0xE]; u32 x10C; u8 pad110[0x3F0 - 0x110];
} Unit;
extern Unit* lbl_804CB810;
extern void memset(void*, int, u32);
extern void fn_8010E41C(u8*, int);
extern const char* fn_80127B28(Unit*);
extern int fn_800FADB8(Unit*);
extern void* fn_800E3C04(const char*, void*);

static inline Unit* UnitAt(int id) { return (u8)id ? &lbl_804CB810[(u8)id - 1] : 0; }

void fn_801A6BFC(void) {
/*P*/
    JyokyoLine* c;
    int i;
    int id;
    Unit* u;
    const char* name;
    int i2;
    u8 army;
    JyokyoSide* p;
    int j;
    int y;
    int x;
    u8 key;
    JyokyoSide* p2;
    int i3;
    int k;
    JyokyoLine* last;
    JyokyoSide* p3;
    JyokyoLine* c3;
/*E*/
    u8 mask[0x10];
    memset(lbl_804CB964->side, 0, sizeof(lbl_804CB964->side));
    fn_8010E41C(mask, 3);
    for (id = 1; id <= 0xFE; id++) {
        u = UnitAt(id);
        if (u->xEC != 0 && mask[u->xF4[8]] != 0) {
            name = fn_80127B28(u);
            key = u->xFD;
            army = u->xF4[8];
            if (!(u->x10C & 0x10000D8) && fn_800FADB8(u) == 0) {
                for (i = 0; i < 4; i++) {
                    p = &lbl_804CB964->side[i];
                    p->side = i;
                    if (army == i) {
                        c = p->line;
                        for (j = 0; j < 5; c++, j++) {
                            if (c->name == 0) {
                                p->n++;
                                c->side = p->side;
                                c->group = key;
                                c->row = j;
                                c->name = name;
                                c->count = 0;
                                c->mark = 0;
                                c->prev = 0;
                                c->next = 0;
                            }
                            if (key == c->group) {
                                c->count++;
                                if ((u->x10C & 0x100) && c->unit == 0) {
                                    c->unit = u;
                                    c->mark = fn_800E3C04("EID_POINT_APP", lbl_804CB960);
                                }
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    y = 0x58;
    x = 0x18;
    for (i2 = 0; i2 < 4; i2++) {
        p2 = &lbl_804CB964->side[lbl_804CB964->order[i2]];
        if (p2->n > 0) {
            p2->x = x;
            p2->y = y;
            y += p2->n * 0x18 + 0x20;
        }
    }
    last = 0;
    for (i3 = 0; i3 < 4; i3++) {
        p3 = &lbl_804CB964->side[lbl_804CB964->order[i3]];
        c3 = p3->line;
        for (k = 0; k < p3->n; c3++, k++) {
            c3->prev = last;
            if (last) last->next = c3;
            last = c3;
        }
    }
}
}
