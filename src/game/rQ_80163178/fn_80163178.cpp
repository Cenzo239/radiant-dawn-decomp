/* AI: when to heal and when to retreat, and the table of the items that the AI uses by a rule of their own
 * (0x80163178..0x80165718 is one original file; these are its functions that have no file of their own).
 * Names are guesses. */
#include "game/rQ_80163178/u_80163178.h"
#pragma use_lmw_stmw on

/* a tile filter, built in place: the class table is stored by hand */
struct Filt {
    void* vt;
    Unit* u;
    Filt(void* v, Unit* w) {
        u = w;
        vt = v;
    }
};
struct Bf110 { u8 pad[0x110]; u16 st : 3; };

extern "C" {
int fn_8016D090(void);
int fn_8016D0B0(Unit*);
#if TARGET_PC
FE10_PROTO u8* fn_80076F54(p32arg);
#else
u8* fn_80076F54(u32);
#endif
u32 fn_8016DF74(Unit*, int, void*, void*);
void fn_80160610(u8, int, int, Unit*, int, int, int, int, int);
extern u8 lbl_80387308[];
#if TARGET_PC
FE10_PROTO int fn_8011B77C(void*, p32arg);
#else
int fn_8011B77C(void*, u32);
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C0;
#else
extern u32 lbl_804CA5C0;
#endif
void fn_80114888(Map*, int);
void fn_80114B44(Map*, int, int);
u32 fn_8016CDEC(Unit*, Filt*);
u32 fn_801645D8(Unit*, int, int);
int fn_8016E29C(Unit*, int, s16*, s16*);
void fn_8016F94C(Unit*, int, int, int, u16, int, int, int);
#if TARGET_PC
FE10_PROTO void fn_80160508(u8, p32arg, int, int, int, int, int);
#else
void fn_80160508(u8, int, int, int, int, int, int);
#endif
int fn_800A05B0(int, int, int);

/* does the unit want to heal? bit 0 of w3B4 keeps the answer */
u32 fn_80163178(Unit* u) {
    u32 r = 0;
    if (fn_8016D0B0(u)) {
        int hp = u->hp;
        if ((f32)hp / (f32)fn_801237EC(u) <= 0.8f) {
            r = 1;
            u->w3B4 |= 1;
        } else {
            r = 0;
            u->w3B4 &= ~1;
        }
    } else if (fn_8016D090()) {
        int hp = u->hp;
        if ((f32)hp / (f32)fn_801237EC(u) <= 0.5f) {
            r = 1;
            u->w3B4 |= 1;
        } else {
            r = 0;
            u->w3B4 &= ~1;
        }
    } else {
        s16 max = fn_801237EC(u);
        u32 pct = 100.0f * (f32)u->hp / (f32)max;
        u8* d = fn_80076F54(u->w3A0);
        if (u->w3B4 & 1) {
            if (d[6] <= pct) {
                u->w3B4 &= ~1;
            } else {
                r = 1;
            }
        } else if (d[5] > pct) {
            r = 1;
            u->w3B4 |= 1;
        }
    }
    return r;
}

BOOL fn_8016335C(Unit* u) {
    if (fn_8016D090() || fn_8016D0B0(u)) {
        return 1;
    }
    return fn_80076F54(u->w3A0)[7] != 0;
}

u8 fn_80163AF0(Unit* u, u16 item) {
    s16 x, y;
    if (fn_8016E29C(u, 1, &x, &y)) {
        fn_8016F94C(u, x, y, 1, item, 1, 0, -1);
        if (lbl_804183F0.done && x == lbl_803CA870.x && y == lbl_803CA870.y) {
            fn_80160508(0x2d, 0, (s8)x, (s8)y, -1, 0, 0);
        }
        return lbl_804183F0.done;
    }
    if (fn_8016E29C(u, 0, &x, &y)) {
        fn_8016F94C(u, x, y, 1, item, 1, 0, -1);
        if (lbl_804183F0.done && x == lbl_803CA870.x && y == lbl_803CA870.y) {
            fn_80160508(0x2d, 0, (s8)x, (s8)y, -1, 0, 0);
        }
        return lbl_804183F0.done;
    }
    return 0;
}

}
static inline u8 Slow(Map* m, Unit* u, int x, int y) {
    if (fn_8011B77C(u->skills, lbl_804CA5C0)) {
        fn_80114888(m, 6);
        fn_80114B44(m, 0xc, -1);
        m->cur[x + y * 0x40] = 0;
        {
            Filt f(lbl_80387308, u);
            if (fn_8016CDEC(u, &f)) {
                return lbl_804183F0.done;
            }
        }
    }
    return 0;
}
extern "C" {

u32 fn_80164938(Unit* u, int a) {
    Map* m;
    int x, y;
    if (fn_8016D090() || fn_8016D0B0(u)) {
        return 0;
    }
    if (a == lbl_803CA870.action) {
        return 0;
    }
    x = lbl_803CA870.x;
    m = &lbl_803EC898;
    y = lbl_803CA870.y;
    if (Slow(m, u, x, y)) {
        return 1;
    }
    return fn_801645D8(u, x, y);
}

BOOL fn_80164A78(Unit* u) {
    Map* m;
    int x, y;
    if (fn_8016D090() || fn_8016D0B0(u)) {
        return 0;
    }
    if (lbl_803CA870.action == 0x2D) {
        return 0;
    }
    x = lbl_803CA870.x;
    m = &lbl_803EC898;
    y = lbl_803CA870.y;
    if (Slow(m, u, x, y)) {
        return 1;
    }
    return 0;
}

u32 fn_80164BA8(Unit* u) {
    Map* m;
    int x, y;
    if (fn_8016D090() || fn_8016D0B0(u)) {
        return 0;
    }
    x = lbl_803CA870.x;
    m = &lbl_803EC898;
    y = lbl_803CA870.y;
    if (Slow(m, u, x, y)) {
        return 1;
    }
    return fn_801645D8(u, x, y);
}

/* An item that the AI uses by a rule of its own, not as a weapon or a staff: record of lbl_80387380. */
struct ItemAct {
    const char* id;                   /* 0x0: item id */
    void* item;                       /* 0x4: the item, looked up by fn_80164CD0 */
    BOOL (*func)(Unit* u, s8 slot);   /* 0x8: try to use the item in `slot`; nonzero when the AI's action is chosen */
};

BOOL fn_80165240(Unit* u, s8 slot);
BOOL fn_80165528(Unit* u, s8 slot);
BOOL fn_80165668(Unit* u, s8 slot);
BOOL fn_80165670(Unit* u, s8 slot);
BOOL fn_80165710(Unit* u, s8 slot);

extern ItemAct lbl_80387380[];

#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma readonly_strings on /* the ids are .rodata (lbl_8036B070..) */
/* read by fn_80164D18 and fn_80164F90 too */
ItemAct lbl_80387380[] = {
    { "IID_TREASUREKEY", 0, fn_80165240 },
    { "IID_DOORKEY", 0, fn_80165528 },
    { "IID_HOLYWATER", 0, fn_80165668 }, /* never */
    { "IID_DETOXDRUG", 0, fn_80165670 },
    { "IID_JACKLIGHT", 0, fn_80165710 }, /* never */
    { 0, 0, 0 },
};
#pragma pop
#endif

void fn_80164CD0(void) {
    ItemAct* p = lbl_80387380;
    while (p->id) {
        p->item = fn_8010B228(p->id);
        p++;
    }
}

/* first tile of the route `p` with a map object of type 0xB (a door): the steps are 1 left, 2 right, 4 down, 8 up and
 * 0x40 the end */
u32 fn_8016510C(Unit* u, u8* p, s16* ox, s16* oy) {
    s16 x = u->x;
    s16 y = u->y;
    while (*p != 0x40) {
        switch (*p) {
        case 1: x--; break;
        case 2: x++; break;
        case 8: y--; break;
        case 4: y++; break;
        }
        {
            BOOL r = 0;
            if (x < lbl_803EC898.x0 || lbl_803EC898.x1 - 1 < x || y < lbl_803EC898.y0 || lbl_803EC898.y1 - 1 < y) {
                r = 1;
            }
            if (!r && fn_800A05B0(0xb, (s8)x, (s8)y)) {
                *ox = x;
                *oy = y;
                return 1;
            }
        }
        p++;
    }
    return 0;
}

/* holy water */
BOOL fn_80165668(Unit* u, s8 slot) {
    return 0;
}

/* antidote: when the unit has one of the statuses in the bits st */
BOOL fn_80165670(Unit* u, s8 slot) {
    s16 x, y;
    if (((Bf110*)u)->st == 0) {
        return 0;
    }
    if (fn_8016DF74(u, 0, &x, &y)) {
        fn_80160610(4, (s8)x, (s8)y, u, (s8)x, (s8)y, slot, 0, 0);
    }
    return lbl_804183F0.done;
}

/* torch */
BOOL fn_80165710(Unit* u, s8 slot) {
    return 0;
}

}
