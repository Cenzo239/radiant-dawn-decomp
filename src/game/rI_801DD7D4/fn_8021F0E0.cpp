/* fn_8021F0E0: draw of a unit's skill capacity line ("<MD_CAPA_E>  used / max"), vertically centred and
   clipped to the widget. Sibling of fn_801E163C.
   Lever: the colour is passed by value and its class copies the four bytes with walking pointers in the copy
   constructor. The walked pointer keeps the address of the argument copy in its own register
   (`addi r4,r1,8` before the bytes, `mr r3,r4` for the call); `c[i] = o.c[i]` addresses the stack directly. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/exp_panel_tu.h"
#pragma auto_inline off
struct C4 {
    u8 c[4];
    C4(const C4& o) {
        u8* d = c;
        const u8* s = o.c;
        for (int i = 0; i < 4; i++) *d++ = *s++;
    }
};
extern "C" {
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E174(int, u32);
void fn_8007E720(f32);
void fn_8007E74C(void (*)(void*, void*), void*);
void fn_8007E7B4(void);
int fn_800CB0FC(f32, int);
const char* fn_800D0864(const char*); /* message text by name */
void fn_800800D4(int);
void fn_80080308(void);
void fn_80080330(f32, f32);
void fn_80080508(C4);
void fn_80080C24(const char*);
u32 fn_80127A90(void* unit);  /* skill capacity of the unit */
int fn_8011B8A4(void* slots); /* capacity used by its 18 skill slots */
int fn_80290D04(char*, int, const char*, ...); /* snprintf */
void fn_801E2204(void*, void*, void*);
void fn_801E2104(void* p, void* arg);
}
struct XY { s16 x, y; };
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual C4* v34(); virtual int v38(); virtual int v3C();
    virtual const char* v40(); virtual int v44();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; void* parent; u8 p40[8]; XY a48; XY a4c; u8* unit;
};

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
void fn_8021F0E0(MV* o, void* a);
void fn_801D5884(void), fn_801D588C(void), fn_801E159C(void), fn_801E1600(void), fn_801E17FC(void), fn_801E1B58(void);
void fn_801E1B60(void), fn_801E1B68(void), fn_801E1B78(void), fn_801E1B80(void), fn_801E1BB0(void), fn_801E2424(void);
void fn_801E2924(void), fn_801E2DF4(void), fn_801E2DF8(void), fn_801E2DFC(void);
void fn_8021D8A0(void), fn_8021DA50(void), fn_8021DA8C(void), fn_8021DAD4(void), fn_8021E00C(void), fn_8021E23C(void);
void fn_8021E6CC(void), fn_8021E734(void), fn_8021E8CC(void), fn_8021EA18(void), fn_8021EA80(void), fn_8021EBF0(void);
void fn_8021ECC8(void), fn_8021ED04(void), fn_8021F084(void);
void fn_8021F2CC(void), fn_8021F30C(void), fn_8021F348(void), fn_8021F388(void), fn_8021F3D8(void), fn_8021F418(void);
void fn_8021F468(void), fn_8021F4A8(void);

/* The virtual tables of the unit's classes, last class first, as the original compiler left them behind the rest of the
   data. The constructors are inline in other link units, which store the tables by these names. Slots of every widget:
   two zero words, destructor, detach a child, find a child, set the drawing state for the panel and for its contents,
   draw, draw the cursor, input, confirm, layout; then draw the panel and draw its contents. The names of slots and
   classes are guesses. */

/* the unit's skill capacity line: a text line with its own draw in the last slot (fn_8021F0E0) */
void* lbl_8038FB10[20] = {
    0, 0, (void*)fn_8021F2CC, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801E17FC, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC, (void*)fn_801E1BB0,
    (void*)fn_801E1B80, (void*)fn_801E1B68, (void*)fn_801E1B78, (void*)fn_801E1B58, (void*)fn_801E159C,
    (void*)fn_801E1B60, (void*)fn_801E1600, (void*)fn_8021F0E0,
};
/* item detail box (id 0x88) */
void* lbl_8038FB60[14] = {
    0, 0, (void*)fn_8021F348, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_8021F084, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC, (void*)fn_8021F30C,
    (void*)fn_8021ECC8, (void*)fn_8021ED04,
};
/* unit panel with the capacity gauge (id 0x86; UnitPanel, unit_panel.h) */
void* lbl_8038FB98[14] = {
    0, 0, (void*)fn_8021F3D8, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_8021EBF0, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC, (void*)fn_8021F388,
    (void*)fn_8021EA18, (void*)fn_8021EA80,
};
/* item detail panel (id 0x87) */
void* lbl_8038FBD0[14] = {
    0, 0, (void*)fn_8021F468, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_8021E8CC, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC, (void*)fn_8021F418,
    (void*)fn_8021E6CC, (void*)fn_8021E734,
};
/* window that spends bonus experience on a unit */
void* lbl_8038FC08[14] = {
    0, 0, (void*)fn_8021F4A8, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_8021DAD4, (void*)fn_8021E00C, (void*)fn_801E2DF8, (void*)fn_8021E23C, (void*)fn_8021D8A0,
    (void*)fn_8021DA50, (void*)fn_8021DA8C,
};
}
#endif

static inline void setR(MV* o, s16 a, s16 b, s16 c, s16 d) { o->a48.x = a; o->a48.y = b; o->a4c.x = c; o->a4c.y = d; }
extern "C" void fn_8021F0E0(MV* o, void* a) {
    char buf[0x80];
    int used;
    int x;
    int ty;
    int cap;
    int y;
    int h;
    cap = fn_80127A90(o->unit);
    used = fn_8011B8A4(o->unit + 0x12c);
    fn_80290D04(buf, 0x80, "#E#C%02x%s#c  %2d / #C%02x%2d#c", 0x1d, fn_800D0864("MD_CAPA_E"), used, 0xc, cap);
    o->v18(a);
    x = o->tx;
    y = o->ty;
    h = (s16)o->v44();
    ty = (y + (h - fn_800CB0FC(1.0f, -1))) >> 1;
    setR(o, 0, 0, o->ix1 - o->ix0, o->iy1 - o->iy0);
    fn_801E2204(o, &o->a48, &o->a48);
    fn_801E2204(o, &o->a4c, &o->a4c);
    fn_8007E154();
    fn_8007E74C(fn_801E2104, &o->a48);
    fn_8007E720(-1.0f);
    fn_8007E174(0, (u16)(o->flags | 3));
    fn_8007E164();
    fn_800800D4(5);
    fn_80080330(x, ty);
    fn_80080508(*o->v34());
    fn_80080C24(buf);
    fn_80080308();
    fn_8007E154();
    fn_8007E7B4();
    fn_8007E164();
}
