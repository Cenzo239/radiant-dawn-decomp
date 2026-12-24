/*
 * fn_800659B0. Start of the trade screen's alternative entry: same body as fn_800656BC
 * (auto/80060000/fn_800656BC.cpp) with the cursor position passed in.
 *   parent: parent proc; x45: stored at proc+0x45; side/index: initial cursor (side < 0: none, then the
 *   cursor goes to the first usable slot and the proc starts at label 0 instead of jumping to label 1).
 * Fills the two 7-slot columns lbl_803CB4D0[2][7] (0x30 bytes each: position, copied item slot from
 * unit+0x1BC+i*0x28, enabled flag) for the two units in lbl_803CA870, creates the help panel, and,
 * when a side is given, refreshes the flags again and jumps to label 1.
 * Exact (round m34). Register colouring: the 0/1 flag is set with `e++` (a local whose definitions are all
 * constants is coloured before every other local); the first refresh shares the function's own `p` by
 * reference (so it is coloured with the own locals, after all inline locals); the second copy has its own
 * declaration order (inline locals are coloured in reverse declaration order).
 */
#include "game/rO_80065D64/types.h"
#pragma use_lmw_stmw on

struct Unit;
struct ItemE;
struct FSlot { ItemE* item; u8 rest[0x24]; };
struct Flags2 { u32 h, l; };
struct Proc;
struct Panel;

/* one cell of the two 7-slot item columns of the trade screen */
struct TradeSlot {
    s16 x, y;      /* 0x00: screen position */
    FSlot item;    /* 0x04 */
    u8 enabled;    /* 0x2C */
    u8 pad[3];
};

struct TradeProc {
    u8 pad0[0x30];
    Unit* a;       /* 0x30: left unit */
    Unit* b;       /* 0x34: right unit */
    s16 x38, x3a;  /* 0x38 */
    u8 side;       /* 0x3C */
    s8 index;      /* 0x3D */
    u8 oldSide;    /* 0x3E */
    u8 oldIndex;   /* 0x3F */
    u8 flag;       /* 0x40 */
    u8 phase;      /* 0x41 */
    u8 x42;        /* 0x42 */
    u8 mode;       /* 0x43 */
    u8 filter;     /* 0x44 */
    u8 x45;        /* 0x45 */
    u8 p46[2];
    Panel* child;  /* 0x48 */
};

struct Context { Unit* a; Unit* b; u8 pad8[0x128]; };

extern "C" {
extern TradeSlot lbl_803CB4D0[2][7];
extern Context lbl_803CA870;
extern u8 lbl_803CAB38[];
extern char lbl_804CA380[8];
Proc* fn_80081194(void* script, Proc* parent);
FSlot* fn_80111C78(FSlot* d, FSlot* s);
void fn_8012CAD8(Unit* u);
Flags2* fn_801116B8(FSlot* s);
void fn_80193054(void);
void* fn_80078CCC(int size, const char* file, int line);
Panel* fn_8017AA08(Panel* p);
void fn_8017A9F8(Panel* p, f32 a, f32 b, f32 c);
void fn_8017A968(Panel* p, const char* name);
void fn_80083DC4(Proc* p, int label);
}

static inline void RefreshSlots(TradeProc* o, TradeSlot*& p)
{
    u8 e;
    TradeSlot* row;
    int j;
    int i;
    row = lbl_803CB4D0[0];
    for (i = 0; i < 2; i++, row += 7) {
        p = row;
        for (j = 0; j < 7; j++, p++) {
            if (o->filter) {
                e = 0;
                if (p->item.item && (fn_801116B8(&p->item)->l & 0x60)) {
                    e++;
                }
                p->enabled = e;
            } else {
                p->enabled = p->item.item != 0;
            }
        }
    }
}
static inline void RefreshSlots2(TradeProc* o)
{
    TradeSlot* p;
    TradeSlot* row;
    u8 e;
    int j;
    int i;
    row = lbl_803CB4D0[0];
    for (i = 0; i < 2; i++, row += 7) {
        p = row;
        for (j = 0; j < 7; j++, p++) {
            if (o->filter) {
                e = 0;
                if (p->item.item && (fn_801116B8(&p->item)->l & 0x60)) {
                    e++;
                }
                p->enabled = e;
            } else {
                p->enabled = p->item.item != 0;
            }
        }
    }
}

static inline int FirstEnabled(int side)
{
    TradeSlot* p = lbl_803CB4D0[0];
    int i = 0;
    for (;; p++, i++) {
        if (i >= 7) {
            i = -1;
            break;
        }
        if (p[side * 7].enabled) {
            break;
        }
    }
    return i;
}

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8037F870[];
extern char lbl_8037F8E4[];
#else
void fn_80063DFC(TradeProc* o);
void fn_800642B4(TradeProc* o);
void fn_8006436C(TradeProc* o);
void fn_800649AC(TradeProc* o);
void fn_80064AF4(TradeProc* o);
void fn_800650DC(TradeProc* o);
void fn_8006556C(TradeProc* o);
void fn_800656A4(TradeProc* o);

#pragma push
#pragma pool_strings off /* the name is an object of its own, before the string pool of the functions */
#pragma readonly_strings on
/* Script of the same screen when fn_800659B0 starts it: it fades in and out by itself and ends. Command words as in
 * lbl_8037F800 (auto/80060000/fn_800656BC.cpp), and 0x2102 screen fade (kind, milliseconds), 0x1104 wait for it. */
void* lbl_8037F870[29] = {
    (void*)0x2003, (void*)"E_TradeFromBase",
    (void*)0x2005, (void*)fn_80063DFC,  /* draw */
    (void*)0x2004, (void*)fn_800656A4,  /* close the help window */
    (void*)0x22102, (void*)200,
    (void*)0x1104,
    (void*)0x1001,                      /* 0: pick the first item */
    (void*)0x200F, (void*)fn_800642B4,
    (void*)0x201A, (void*)fn_8006436C,
    (void*)0x11001,                     /* 1: pick the second item, exchange the two */
    (void*)0x200F, (void*)fn_800649AC,
    (void*)0x201A, (void*)fn_80064AF4,
    (void*)0x200F, (void*)fn_800650DC,
    (void*)0x100C,
    (void*)0x21001,                     /* 2: write the items back to the units and leave */
    (void*)0x200F, (void*)fn_8006556C,
    (void*)0x32102, (void*)200,
    (void*)0x1104,
    0,
};
#pragma pop

/* Strings of inline functions of the original: the compiler keeps each one as an object of its own, outside the string
 * pool and in writable memory, after the tables. */
char lbl_8037F8E4[] = "MESS_COMMON_HELP00";          /* message of the help window (fn_800656BC, fn_800659B0) */
char lbl_8037F8F8[] = "SFX_SYS_CURSOR_WINDOW_MOVE1"; /* sound of the cursor in fn_8006436C */
char lbl_8037F914[] = "SFX_SYS_CURSOR_WINDOW_MOVE1"; /* the same in fn_80064AF4 */
#endif
}

extern "C" void fn_800659B0(Proc* parent, u8 x45, s8 side, s8 index)
{
    TradeSlot* p;
    int i;
    int j;
    int x;
    TradeSlot* row2;
    TradeSlot* p2;
    TradeSlot* row;
    TradeProc* o;
    int y;
    int off;
    Panel* m;
    o = (TradeProc*)fn_80081194(lbl_8037F870, parent);
    Unit* ua = lbl_803CA870.a;
    Unit* ub = lbl_803CA870.b;
    o->a = ua;
    o->b = ub;
    o->x3a = -1;
    o->x38 = -1;
    o->mode = 0;
    o->flag = 0;
    row = lbl_803CB4D0[0];
    x = 0x26;
    for (i = 0; i < 2; i++, row += 7) {
        p = row;
        j = 0;
        y = 0x77;
        off = 0;
        for (; j < 7; j++, p++, y += 0x1c, off += 0x28) {
            p->x = x;
            p->y = y;
            if (i) {
                p->x += 0x12a;
            }
            if (i) {
                fn_80111C78(&p->item, (FSlot*)((u8*)o->b + off + 0x1bc));
            } else {
                fn_80111C78(&p->item, (FSlot*)((u8*)o->a + off + 0x1bc));
            }
        }
    }
    o->filter = 0;
    fn_8012CAD8(o->a);
    fn_8012CAD8(o->b);
    RefreshSlots(o, p);
    o->side = 0;
    o->index = FirstEnabled(0);
    if (o->index < 0) {
        o->side = 1;
        o->index = FirstEnabled(1);
    }
    o->oldSide = 0;
    o->oldIndex = 0;
    fn_80193054();
    lbl_803CAB38[0x92c] = 15;
    m = (Panel*)fn_80078CCC(0x30, lbl_804CA380, 0);
    if (m) {
        m = fn_8017AA08(m);
    }
    o->child = m;
    fn_8017A9F8(m, 0.0f, 400.0f, 100.0f);
    fn_8017A968(o->child, lbl_8037F8E4);
    o->phase = 1;
    o->x45 = x45;
    o->x42 = 1;
    if (side >= 0) {
        o->phase = 0;
        o->flag = 0;
        RefreshSlots2(o);
        o->side = side;
        o->index = index;
        fn_80083DC4((Proc*)o, 1);
    }
}
