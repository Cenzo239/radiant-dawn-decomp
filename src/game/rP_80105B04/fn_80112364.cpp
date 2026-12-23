/* fn_80112364: forge price = sum of the four part prices (mt, hit, crt, wt), i.e. the bodies of fn_801120C0, fn_8011215C,
   fn_80112214 and fn_801122C8 inlined. Proposed name: ForgeSlotPrice.
   Lever: the default is `v = v < 0 ? Get(s) : v;` with an s8 getter inline. An `if (v < 0)` statement makes the four
   float-to-int conversions share one stack slot. */
#include "game/rP_80105B04/rp.h"
struct ItemE {
    char* name;  /* 0 */
    char* id;    /* 4 */
    u8 pad8[6];
    u16 idx;     /* 0xE */
    u16 price;   /* 0x10 */
    u8 pad12[9];
    u8 maxUses;  /* 0x1B */
    u8 pad1C[0x38 - 0x1C];
    u32 fh;      /* 0x38 */
    u32 fl;      /* 0x3C */
};
struct Color { u8 r, g, b, a; };
struct FSlot {
    ItemE* item; /* 0 */
    u8 uses;     /* 4 */
    u8 f80 : 1;  /* 5 */
    u8 f40 : 1;
    u8 f20 : 1;
    u8 f10 : 1;
    u8 f08 : 1;
    u8 f04 : 1;
    u8 f02 : 1;
    u8 f01 : 1;
    char name[0x18]; /* 6 */
    s8 mt;   /* 0x1E */
    s8 hit;  /* 0x1F */
    s8 crt;  /* 0x20 */
    s8 wt;   /* 0x21 */
    Color col; /* 0x22 */
    u8 x26;
};
extern "C" {
static inline u32 BaseVal(FSlot* s) {
    u16 p = 0;
    if (s->item) p = s->item->price;
    return p * s->uses;
}
static inline int Calc(FSlot* s, s8 w) {
    return (f32)(w * w) * (0.1f * (f32)BaseVal(s));
}
static inline s8 SlotMt(FSlot* s) { return s->f20 ? s->mt : 0; }
static inline s8 SlotHit(FSlot* s) { return s->f20 ? s->hit : 0; }
static inline s8 SlotCrt(FSlot* s) { return s->f20 ? s->crt : 0; }
static inline s8 SlotWt(FSlot* s) { return s->f20 ? s->wt : 0; }
static inline int MtPrice(FSlot* s, s8 v) {
    v = v < 0 ? SlotMt(s) : v;
    return Calc(s, v);
}
static inline int HitPrice(FSlot* s, s8 v) {
    v = v < 0 ? SlotHit(s) : v;
    return Calc(s, v / 5);
}
static inline int CrtPrice(FSlot* s, s8 v) {
    v = v < 0 ? SlotCrt(s) : v;
    return Calc(s, v / 3);
}
static inline int WtPrice(FSlot* s, s8 v) {
    v = v < 0 ? SlotWt(s) : v;
    return Calc(s, v);
}
int fn_80112364(FSlot* s, s8 a, s8 b, s8 c, s8 d) {
    int r = MtPrice(s, a);
    r += HitPrice(s, b);
    r += CrtPrice(s, c);
    r += WtPrice(s, d);
    return r;
}
}
