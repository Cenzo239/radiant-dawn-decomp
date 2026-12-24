/* fn_801A7FDC: class change / level up screen: per-frame state machine (fade in, stat growth one stat at a time with the
 * "up" markers, wait for input, fade out), then the backdrop and the two draw passes. */
#include "game/rF_8017F400/u_801A7D34.h"
#pragma use_lmw_stmw off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D360) */
extern "C" {
class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual u32 held(); /* +0x48 */
};
typedef struct GNode { u8 pad[8]; s16 x8; u8 padA[0x64 - 0xA]; u8 r, g, b, a; } GNode;
typedef struct GMdl { u8 pad[0x30]; GNode* n; } GMdl;
typedef struct LC4 { u8 r, g, b, a; } LC4;
#if !TARGET_PC /* the port takes the shared data objects from the dtk split */
/* x and y of each stat in the window (fn_801A8E20 draws at them too): four in the left column, four in the right one,
   then the two of a class change below them */
s16 lbl_80388F00[10] = { 0x2A, 0x2A, 0x2A, 0x2A, 0xAB, 0xAB, 0xAB, 0xAB, 0x2A, 0xAB };
s16 lbl_80388F14[10] = { 0x20, 0x42, 0x63, 0x84, 0x20, 0x42, 0x63, 0x84, 0xA5, 0xA5 };
#endif
/* the order in which they grow: down the left column, then down the right one */
static u8 sOrd[10] = { 0, 1, 2, 3, 8, 4, 5, 6, 7, 9 };
extern Pad* lbl_804CB5B8;
extern f32 fn_8017F68C(int, f32, f32, f32, f32);
extern void fn_80253EE4(const char*, f32);
extern GMdl* fn_800E3C04(const char*, void*);
extern void fn_800E48AC(GMdl*, f32, f32, f32);
extern void fn_800E4AD4(GMdl*, f32);
extern void* fn_80193198(void);
extern void fn_8004B120(void*, void*);
extern void fn_800C835C(int, int);
extern void fn_80083B78(void*);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E7DC(int);
#if TARGET_PC
extern FE10_PROTO void fn_8007E174(p32arg, int);
#else
extern void fn_8007E174(int, int);
#endif
extern void fn_800800D4(int);
extern void fn_80080348(f32, f32, f32, f32);
extern void fn_80080368(f32, f32, f32, f32);
extern void fn_800804D4(int, int, int, int);
extern void fn_80080578(int);
extern void fn_80080308(void);
extern void fn_801A88A4(LevelUp*, f32, f32);
extern void fn_801A8E20(LevelUp*, f32, f32, f32, f32);
static inline void SetC(GNode* n, LC4 c) { n->r = c.r; n->g = c.g; n->b = c.b; n->a = c.a; }
void fn_801A7FDC(LevelUpProc* p) {
    /*P*/
    f32 bx;
    f32 by;
    f32 cx;
    f32 cy;
    f32 ay;
    int k;
    LevelUp* d;
    u32 held;
    f32 ax;
    GMdl* m;
    GMdl* m6;
    int o;
    int lim;
/*E*/
    d = p->d;
    held = lbl_804CB5B8->held();
    if (d->mode == 0) { ax = 445.0f; ay = 363.0f; bx = 27.0f; by = 105.0f; cx = 26.0f; cy = 159.0f; }
    if (d->mode == 1) { ax = 445.0f; ay = 361.0f; bx = 20.0f; by = 80.0f; cx = 22.0f; cy = 129.0f; }
    if (d->mode == 2) { ax = 445.0f; ay = 359.0f; bx = 22.0f; by = 76.0f; cx = 23.0f; cy = 126.0f; }
    if (d->state >= 9 && (held & 0xFFF0)) d->flags |= 1;
    switch (d->state) {
    case 0:
        d->state = 1;
        d->timer = 0;
        break;
    case 1:
        if (++d->timer >= 20) { d->state = 2; d->timer = 0; }
        break;
    case 2:
        ax = fn_8017F68C(4, ax, ax, ++d->timer, 10.0f);
        d->alpha = fn_8017F68C(0, 0.0f, 255.0f, d->timer, 15.0f);
        if (d->timer >= 15) { d->state = 5; d->timer = 0; }
        break;
    case 5:
        if (++d->timer >= 30) {
            if (d->mode == 0) { d->state = 6; d->timer = 0; }
            else { d->state = 7; d->timer = 0; fn_80253EE4("SFX_SYS_CLASS_CHANGE1", 0.0f); }
        }
        break;
    case 6: {
        fn_80253EE4("SFX_SYS_LV_UP1", 0.0f);
        m6 = fn_800E3C04("EID_STATUS", p);
        fn_800E48AC(m6, 255.0f + bx, 23.0f + by, 0.0f);
        m6->n->x8 = 0;
        d->levelTime[0] = 0x3C;
        d->levelTime[1] = 0x41;
        d->levelTime[2] = 0x46;
        d->state = 9;
        d->timer = 0x23;
        d->level++;
        break;
    }
    case 7:
        d->open = fn_8017F68C(0, 1.0f, 0.0f, ++d->timer, 10.0f);
        if (d->timer >= 10) {
            d->state = 8;
            d->timer = 0;
            d->level = 1;
            d->job = *(u8**)(d->job + 0x14);
        }
        break;
    case 8:
        d->open = fn_8017F68C(0, 0.0f, 1.0f, ++d->timer, 10.0f);
        if (d->timer >= 10) { d->state = 9; d->timer = 0x19; }
        break;
    case 9:
        if (--d->timer <= 0) { d->state = 10; d->timer = 0; }
        break;
    case 10:
    next:
        for (;;) {
            if (d->step >= 10) { d->state = 0x13; goto end; }
            o = sOrd[d->step];
            lim = d->mode == 0 ? 8 : 10;
            if (o < lim && d->gain[o] != 0) {
                d->state = 0xF;
                d->timer = 0;
                if (!(d->flags & 1)) goto end;
                break;
            }
            d->step++;
        }
    case 15:
    c15: {
        k = sOrd[d->step];
        if (!(d->flags & 2)) fn_80253EE4("SFX_SYS_PARAMETER_UP1", 0.0f);
        if (d->flags & 1) d->flags |= 2;
        m = fn_800E3C04("EID_STATUS", p);
        fn_800E48AC(m, 52.0f + (cx + lbl_80388F00[k]), 12.0f + (cy + lbl_80388F14[k]), 0.0f);
        m->n->x8 = 0;
        d->mark[k].on = 5;
        m = fn_800E3C04("EID_ARROW2", p);
        d->mark[k].arrow = m;
        fn_800E48AC(m, 105.0f + (cx + lbl_80388F00[k]), 7.0f + (cy + lbl_80388F14[k]), 0.0f);
        m->n->x8 = 0;
        fn_800E4AD4(m, 0.05f);
        {
            LC4 c;
            c.r = m->n->r; c.g = m->n->g; c.b = m->n->b; c.a = 0xFF;
            SetC(m->n, c);
        }
        d->state = 0x10;
        d->timer = 0;
        d->scale[k] = 2.0f;
        if (d->flags & 1) {
            d->state = 10;
            d->step++;
            d->timer = 0;
            goto next;
        }
        break;
    }
    case 16:
        if (++d->timer >= 20 || (d->flags & 1)) {
            d->state = 10;
            d->step++;
            d->timer = 0;
        }
        break;
    case 19:
        d->timer++;
        switch (d->mode) {
        case 1:
        case 2:
            if (d->timer >= 1200 || (d->timer >= 20 && (held & 0xFFF0))) { d->timer = 0; d->state = 0x14; }
            break;
        case 0:
            if (d->timer >= 180 || (d->timer >= 20 && (held & 0xFFF0))) { d->timer = 0; d->state = 0x14; }
            break;
        }
        break;
    case 20:
        fn_8004B120(fn_80193198(), p);
        d->state = 0x15;
        break;
    case 21:
        ax = fn_8017F68C(4, ax, ax, ++d->timer, 10.0f);
        if (d->timer >= 10) {
            d->state = 0x19;
            d->timer = 0;
            if (d->mode) fn_800C835C(3, 500);
        }
        break;
    case 25:
        d->timer++;
        if (d->mode == 0) d->alpha = fn_8017F68C(0, 255.0f, 0.0f, d->timer > 15 ? 15 : d->timer, 15.0f);
        else d->alpha = 0xFF;
        if (d->timer >= 30) fn_80083B78(p);
        break;
    }
end:
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 8.0f, 1.0f);
    fn_8007E7DC(d->alpha);
    fn_8007E164();
    fn_8007E154();
    fn_8007E174(0, 0x12);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080348(0.0f, 0.0f, 0.0f, 0.0f);
    fn_80080368(608.0f, 448.0f, 0.0f, 0.0f);
    fn_800804D4(0, 0, 0, 0x40);
    fn_80080578(0);
    fn_80080308();
    fn_801A88A4(d, ax, ay);
    fn_801A8E20(d, bx, by, cx, cy);
}
}
