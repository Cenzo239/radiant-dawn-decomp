/* The unit table: its creation and reset, 8012CB70..8012CC80, and the search of a person's unit, 8012CE54..8012CF28 (split
   from fn_8012C5D8.cpp: other TU). */
#include "game/rH_80112B48/u_8012CB70.h"
#pragma auto_inline off

extern "C" {

extern void* fn_80076F54(void*);
extern void* fn_800791B0(u32);
extern void* fn_8028BE18(void*, void*, void*, u32, u32);
extern void fn_8012E264(void* u);
extern void fn_8002E1EC(void* p, int flag);
extern void fn_8010DF10(void*, int);
extern void fn_801221E8(Unit*, int);
extern void fn_8010E168(void*, Unit*);

void fn_8012CB70(void) {
    if (lbl_804CB810 == 0) {
        lbl_804CB810 = (Unit*)fn_8028BE18(fn_800791B0(0x3E830), fn_8012E264, fn_8002E1EC, 0x3f0, 0xfe);
    }
    if (lbl_804CB814 == 0) {
        lbl_804CB814 = (Team*)fn_8028BE18(fn_800791B0(0x94), 0, 0, 0xc, 0xb);
    }
}

void fn_8012CBF0(void) {
    int i;
    int off;
    off = 0;
    for (i = 0; i < 0xb; i++) {
        fn_8010DF10((u8*)lbl_804CB814 + off, (u8)i);
        off += 0xc;
    }
    i = 0;
    off = 0;
    for (; i < 0xfe; i++) {
        fn_801221E8((Unit*)((u8*)lbl_804CB810 + off), i + 1);
        fn_8010E168((u8*)lbl_804CB814 + 0x30, (Unit*)((u8*)lbl_804CB810 + off));
        off += 0x3f0;
    }
}

static inline Unit* FindUnit(Person* p) {
    if (p == 0) {
        return 0;
    }
    {
        Team* t = lbl_804CB814;
        int i;
        for (i = 0; i < 0xb; i++) {
            Unit* u;
            for (u = t->head; u; u = u->next) {
                if (u->person && u->person == p) {
                    return u;
                }
            }
            t++;
        }
    }
    return 0;
}

Unit* fn_8012CE54(void* id) {
    return FindUnit((Person*)fn_80076F54(id));
}

Unit* fn_8012CECC(Person* p) {
    if (p == 0) {
        return 0;
    }
    {
        Team* t = lbl_804CB814;
        int i;
        for (i = 0; i < 0xb; i++) {
            Unit* u;
            for (u = t->head; u; u = u->next) {
                if (u->person && u->person == p) {
                    return u;
                }
            }
            t++;
        }
    }
    return 0;
}


}
