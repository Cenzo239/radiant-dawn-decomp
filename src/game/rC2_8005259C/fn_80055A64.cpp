/* Step of the process E_WHOLEATK (lbl_8037DF90): sets up a battle (fn_800269E4) and applies the HP change.
 * The two battle records are compound literals in the call, so the second one is built first.
 * min() takes (value, limit) rvalues from getters and compares `b < a`: the limit is then evaluated
 * first and its temporaries are coloured after the HP difference. The literal 0 bound to a reference is an object of
 * its own, lbl_804CA348 (.sdata). */
#include "game/rC2_8005259C/base.h"
#include "game/rC2_8005259C/u_80053E7C.h"
struct AUnit { u8 pad[0x102]; s8 x; s8 y; };
struct Ctx { AUnit* p0; u8 pad4[8]; u8 bc; u8 pad[4]; s8 b11; s8 b12; u8 p13[3]; s8 b16; u8 p17; int x18; int x1c; int x20; };
struct SubU { u8 pad[0x44a]; s16 h44a; };
struct Big { u8 pad[0x448]; s16 h448; u8 p[0x4a0 - 0x44a]; SubU sub; };
/* One side of a battle to set up; layout from fn_800269E4.cpp. */
struct Spec { AUnit* u; s8 x; s8 y; s8 idx; u8 f7; void* item; u8 fc; };
struct Gd { u8 pad[0x28]; };
struct Lv { u8 pad[4]; int x4; };
extern "C" {
extern Ctx lbl_803CA870;
extern Big lbl_803C8E80;
extern u8 lbl_803E7320[];
Lv* fn_800CFD3C(void*);
AUnit* fn_800CFB0C(Lv* c);
void* fn_80030CBC(Big*);
void fn_80111B64(Gd*, void*);
void fn_80111C24(Gd*, int);
u8 fn_80127520(AUnit*);
void fn_800269E4(Big*, const Spec&, const Spec&);
void fn_8002742C(Big*, int);
s16 fn_801237EC(SubU*);
void fn_8002BDA0(Big*, s16);
void fn_800E9530(void*, int);
void fn_8002C170(Big*);
u8 fn_80120928(AUnit*, AUnit*);
int fn_80089D68(int);
int fn_80121DEC(AUnit*);
void fn_80108948(void*, SubU*, int);
void fn_80108A20(void*, SubU*, int);
void fn_8002C06C(Big*, int);
}
static inline const int& minR(const int& a, const int& b) { return b < a ? b : a; }
static inline const int& maxR(const int& a, const int& b) { return a < b ? b : a; }

static inline int limitOf(Ctx* c) { return c->x20; }
static inline int valueOf(Lv* l) { return l->x4; }

#pragma use_lmw_stmw on
extern "C" void fn_80055A64(void* p) {
    Gd g;
    AUnit* a0;
    Lv* lv = fn_800CFD3C(lbl_803E7320);
    a0 = lbl_803CA870.p0;
    AUnit* u = fn_800CFB0C(lv);
    fn_80111B64(&g, fn_80030CBC(&lbl_803C8E80));
    fn_800269E4(&lbl_803C8E80,
                (Spec){a0, lbl_803CA870.b11, lbl_803CA870.b12, -1, 0, &g, 1},
                (Spec){u, u->x, u->y, fn_80127520(u), 1, 0, 1});
    fn_8002742C(&lbl_803C8E80, 0xf);
    {
        SubU* s = &lbl_803C8E80.sub;
        int d = lbl_803C8E80.h448 - s->h44a;
        d -= lbl_803CA870.x1c *
             maxR(minR(valueOf(lv), limitOf(&lbl_803CA870)) - lbl_803CA870.x18, 0);
        if (d > fn_801237EC(s)) {
            d = fn_801237EC(s);
        }
        if (d < 0) {
            d = 0;
        }
        fn_8002BDA0(&lbl_803C8E80, -d);
    }
    fn_800E9530(p, 0);
    fn_80111C24(&g, -1);
}
