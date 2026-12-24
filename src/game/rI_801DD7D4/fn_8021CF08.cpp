/* fn_8021CF08: draw of a small stat box (might / hit / critical card): the localised title centred on the
   first line, then either one value line (when the fourth value is positive) or three value lines 0x1b apart.
   This is slot 0x1c of the vtable lbl_8038F7F0; the value lines are drawn by its slot 0x34 (fn_8021CDCC).
   Levers: the position and the inner width come from s16 inline getters, and the title is an inline of its
   own whose locals `cx`, `cy` are coloured before the function's `y` and `name`. With plain field reads `y`
   is over the allocator's limit of live neighbours (about 17) and is coloured right after `x`, before `o`. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/forge_tu.h"
#pragma auto_inline off
extern "C" {
const char* fn_800D0864(const char*);
int fn_800CA3DC(f32, const char*, int);
int fn_800CB0FC(f32, int);
void fn_800CB278(int, int, int, const char*, ...);
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E174(int, u32);
}
struct St { const char* name; s8 v0, v1, v2, v3; };
class SB { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(void*); virtual int v34(s16, s16, const char*, int);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; u8 p40[4]; St* st;
};

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
void fn_8021CF08(SB* o, void* c);
void fn_801D5884(void), fn_801D588C(void), fn_801E2424(void), fn_801E2924(void), fn_801E2DF4(void), fn_801E2DF8(void);
void fn_801E2DFC(void), fn_801E30C8(void), fn_801E31D4(void), fn_802049A0(void), fn_80204A00(void);
void fn_80216A1C(void), fn_80216A8C(void), fn_80216D74(void), fn_80216DA0(void), fn_80216F84(void), fn_802170D8(void);
void fn_80217220(void), fn_80217328(void), fn_80217368(void), fn_802173C0(void), fn_80217638(void), fn_80217658(void);
void fn_802176A0(void), fn_8021773C(void), fn_802179DC(void), fn_80217BC4(void), fn_80217C34(void), fn_80217CD4(void);
void fn_80217DF8(void), fn_80218448(void), fn_802185D4(void), fn_8021876C(void), fn_80218B38(void), fn_80218B78(void);
void fn_80218C34(void), fn_80218C8C(void), fn_80219018(void), fn_8021991C(void), fn_80219C64(void), fn_80219C68(void);
void fn_8021A27C(void), fn_8021A89C(void), fn_8021A8F4(void), fn_8021ABE4(void), fn_8021B408(void), fn_8021B444(void);
void fn_8021BA28(void), fn_8021BA84(void), fn_8021BFC0(void), fn_8021C31C(void), fn_8021C68C(void), fn_8021C6DC(void);
void fn_8021C6F8(void), fn_8021C6FC(void), fn_8021CA54(void), fn_8021CBC8(void), fn_8021CCE0(void), fn_8021CD64(void);
void fn_8021CDCC(void), fn_8021D0BC(void), fn_8021D108(void), fn_8021D110(void), fn_8021D118(void), fn_8021D120(void);
void fn_8021D174(void), fn_8021D17C(void), fn_8021D1CC(void), fn_8021D21C(void), fn_8021D25C(void), fn_8021D268(void);
void fn_8021D2C0(void), fn_8021D2FC(void), fn_8021D33C(void), fn_8021D344(void), fn_8021D34C(void), fn_8021D360(void);
void fn_8021D368(void), fn_8021D41C(void), fn_8021D424(void), fn_8021D42C(void), fn_8021D628(void), fn_8021D6EC(void);
void fn_8021D72C(void);

/* The virtual tables of the unit's classes, last class first, as the original compiler left them behind the rest of the
   data. Constructors inlined into other link units store them by these names.
   Slots of every widget: two zero words, destructor, detach a child, find a child, set the drawing state for the panel
   and for its contents, draw, draw the cursor, input, confirm, layout. The lists go on with: set/get the cursor, set/get
   the active flag, set/get the cursor's screen position, help message id, position of the cursor's line, show an item,
   number of lines, draw the selection bar, draw the panel. The names of slots and classes are guesses. */

/* stat box of a card */
void* lbl_8038F7F0[14] = {
    0, 0, (void*)fn_8021D21C, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_8021CF08, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC, (void*)fn_8021D1CC,
    (void*)fn_8021CD64, (void*)fn_8021CDCC,
};
/* the selector with the five cards */
void* lbl_8038F828[16] = {
    0, 0, (void*)fn_8021D268, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_8021C6FC, (void*)fn_8021CA54, (void*)fn_8021CBC8, (void*)fn_8021CCE0, (void*)fn_8021C31C,
    (void*)fn_8021D25C, (void*)fn_8021C68C, (void*)fn_8021C6DC, (void*)fn_8021C6F8,
};
/* a card (CardW, card_widget.h) */
void* lbl_8038F868[12] = {
    0, 0, (void*)fn_8021BA84, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_8021BFC0, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC, (void*)fn_8021D17C,
};
/* coin panel */
void* lbl_8038F898[14] = {
    0, 0, (void*)fn_8021D2FC, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_8021BA28, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC, (void*)fn_8021D2C0,
    (void*)fn_8021B408, (void*)fn_8021B444,
};
/* window with the finished weapon's parameters (fn_8021A47C, not virtual, adds a card's bonus to one of them) */
void* lbl_8038F8D0[25] = {
    0, 0, (void*)fn_8021D368, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_8021ABE4, (void*)fn_80216DA0, (void*)fn_80216F84, (void*)fn_802170D8, (void*)fn_8021A27C,
    (void*)fn_8021D360, (void*)fn_8021D108, (void*)fn_80204A00, (void*)fn_8021D110, (void*)fn_8021D34C,
    (void*)fn_8021D344, (void*)fn_8021D33C, (void*)fn_80216A1C, (void*)fn_80216A8C, (void*)fn_8021D118,
    (void*)fn_80216D74, (void*)fn_8021A89C, (void*)fn_8021A8F4,
};
/* the forging window: the lines for the parameters and the colour */
void* lbl_8038F934[27] = {
    0, 0, (void*)fn_8021D42C, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_80219018, (void*)fn_8021991C, (void*)fn_80219C64, (void*)fn_80219C68, (void*)fn_8021876C,
    (void*)fn_8021D360, (void*)fn_8021D108, (void*)fn_80204A00, (void*)fn_8021D110, (void*)fn_8021D34C,
    (void*)fn_8021D344, (void*)fn_80218B38, (void*)fn_80218B78, (void*)fn_80216A8C, (void*)fn_8021D41C,
    (void*)fn_80216D74, (void*)fn_80218C34, (void*)fn_8021D424, (void*)fn_8021D174, (void*)fn_80218C8C,
};
/* list of a kind's materials, with the parameters of the weapon under the cursor */
void* lbl_8038F9A0[25] = {
    0, 0, (void*)fn_8021D628, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_80217DF8, (void*)fn_80218448, (void*)fn_802185D4, (void*)fn_802170D8, (void*)fn_8021773C,
    (void*)fn_8021D360, (void*)fn_8021D108, (void*)fn_80204A00, (void*)fn_8021D110, (void*)fn_8021D34C,
    (void*)fn_8021D344, (void*)fn_8021D33C, (void*)fn_80217BC4, (void*)fn_80216A8C, (void*)fn_802179DC,
    (void*)fn_80216D74, (void*)fn_80217C34, (void*)fn_80217CD4,
};
/* title strip with the item's name, on top of the windows */
void* lbl_8038FA04[13] = {
    0, 0, (void*)fn_8021D6EC, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_802176A0, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC, (void*)fn_8021D120,
    (void*)fn_80217658,
};
/* list of the six weapon kinds */
void* lbl_8038FA38[25] = {
    0, 0, (void*)fn_8021D72C, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_802173C0, (void*)fn_80216DA0, (void*)fn_80216F84, (void*)fn_80217638, (void*)fn_802049A0,
    (void*)fn_8021D360, (void*)fn_8021D108, (void*)fn_80204A00, (void*)fn_8021D110, (void*)fn_8021D34C,
    (void*)fn_8021D344, (void*)fn_80217328, (void*)fn_80216A1C, (void*)fn_80216A8C, (void*)fn_8021D118,
    (void*)fn_80216D74, (void*)fn_80217368, (void*)fn_80217220,
};
/* base class of the lists (fn_802167C8 constructs it, fn_8021696C is its destructor). Its zero slots are the destructor,
   draw and draw the panel: never called, because every list has its own. */
void* lbl_8038FAA0[24] = {
    0, 0, 0, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    0, (void*)fn_80216DA0, (void*)fn_80216F84, (void*)fn_802170D8, (void*)fn_8021D0BC,
    (void*)fn_8021D360, (void*)fn_8021D108, (void*)fn_80204A00, (void*)fn_8021D110, (void*)fn_8021D34C,
    (void*)fn_8021D344, (void*)fn_8021D33C, (void*)fn_80216A1C, (void*)fn_80216A8C, (void*)fn_8021D118,
    (void*)fn_80216D74, 0,
};
/* help message id of the card selector: fn_8021D25C (an inline virtual, linked as a unit of its own) returns it */
char lbl_8038FB00[] = "MH_BSELCARD";
}
#endif

static inline s16 left(SB* o) { return o->tx; }
static inline s16 top(SB* o) { return o->ty; }
static inline s16 width(SB* o) { return o->ix1 - o->ix0; }
static inline void title(SB* o, const char* name) {
    int cx = (width(o) - fn_800CA3DC(1.0f, name, -1)) >> 1;
    int cy = (0x1b - fn_800CB0FC(1.0f, -1)) >> 1;
    fn_8007E154();
    fn_8007E174(0, (u16)(o->flags | 3));
    fn_8007E164();
    fn_800CB278(cx, (s16)(cy + 2), 1, name);
}
extern "C" void fn_8021CF08(SB* o, void* c) {
    s16 x;
    s16 y;
    const char* name;
    o->v30(c);
    o->v18(c);
    x = left(o);
    y = top(o);
    name = fn_800D0864(o->st->name);
    title(o, name);
    if (o->st->v3 > 0) {
        o->v34(x, y, "MIID_COIN", o->st->v3);
    } else {
        o->v34(x, y, "MP_POW", o->st->v0);
        y += 0x1b;
        o->v34(x, y, "MP_HIT", o->st->v1);
        y += 0x1b;
        o->v34(x, y, "MP_CRIT", o->st->v2);
    }
}
