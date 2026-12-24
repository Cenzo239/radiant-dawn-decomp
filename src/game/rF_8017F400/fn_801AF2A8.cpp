/* The result of a trial map: turns, play time and ranks. In the non-Japanese branch the rank byte is widened at its
   definition: `r = (int)fn_800634D8(gb2);` into a u8 r declared at function level. */
#include "game/rF_8017F400/u_801ADE00.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D68C) */
extern "C" {

struct C4 { u8 r, g, b, a; };
typedef struct Lang { u8 pad[0x1BC8]; s8 lang; } Lang;
extern u8 lbl_803CAB38[]; /* the save: +0x10 chapter, +0x12 turns */
extern void fn_8017FA84(s64, u32*, u32*, u32*); /* time to hours, minutes, seconds */
extern void fn_801BCA5C(f32);
extern void fn_801BCA94(void);
extern const C4* fn_800CD204(int);
extern void** fn_80006A0C(void*, int);
extern void fn_801BC88C(void*, int, C4, int, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern Lang* fn_8024BC94(void);
extern const char* fn_800D0864(const char*); /* text of a message */
extern int fn_800CA3DC(const char*, int, f32); /* its width */
extern void fn_800CB3A8(f32, f32, s16, s16, int, int, int, const char*, ...);
/* the letters of the ranks: tactics, survivors, battles and all together */
extern u8 fn_800634D8(void*);
extern u8 fn_80063568(void*);
extern u8 fn_80063620(void*);
extern u8 fn_8006376C(void*);

static inline C4 Mk(const C4* q) {
    C4 c;
    c.r = q->r; c.g = q->g; c.b = q->b; c.a = 0xFF;
    return c;
}
static inline void Tile2(TrialResult* d, int b, const C4* q, f32 px, f32 py, f32 z) {
    C4 c0 = Mk(q);
    u16* t = *(u16**)fn_80006A0C(d->arch, b);
    f32 w = t[1];
    f32 h = t[0];
    fn_801BC88C(d->arch, b, c0, 0x11, 0, px, py, px + w, py + h, z, z, w, h);
}
void fn_801AF2A8(TrialResult* d, f32 x, f32 y) {
    u32 h, m, s;

    const char* nm;
    u8 r;
    u8* gb1;
    u8* gb2;

    fn_8017FA84(d->time, &h, &m, &s);
    if (h > 0x63) { h = 0x63; m = 0x3B; s = 0x3B; }
    fn_801BCA5C(-1.0f);
    Tile2(d, 0, fn_800CD204(1), x, y, 0.0f);
    fn_801BCA5C(-1.0f);
    fn_801BCA94();
    if (fn_8024BC94()->lang == 0) {
    gb1 = lbl_803CAB38;
    fn_800CB3A8(1.0f, 0.0f, 96f + x, 48f + y, 1, 1, 0, fn_800D0864("MTM_TRI_RES_COMP_TURN"));
    fn_800CB3A8(1.2f, 0.0f, 216f + x, 44f + y, 6, 1, 0, "%d", *(s16*)(gb1 + 0x12));
    fn_800CB3A8(1.0f, 0.0f, 248f + x, 48f + y, 1, 1, 0, fn_800D0864("MTM_TRI_RES_TURN"));
    fn_800CB3A8(1.0f, 0.0f, 94f + x, 80f + y, 1, 1, 0, "#C01%s  #C06%02d\x81\x46%02d\x81\x46%02d", fn_800D0864("MTM_TRI_RES_PLAYTIME"), h, m, s);
    fn_800CB3A8(1.0f, 0.0f, 94f + x, 112f + y, 1, 1, 0, fn_800D0864("MTM_TRI_RES_TACT_RANK"));
    fn_800CB3A8(1.2f, 0.0f, 182f + x, 108f + y, 6, 1, 0, "%c", fn_800634D8(gb1));
    fn_800CB3A8(1.0f, 0.0f, 254f + x, 112f + y, 1, 1, 0, fn_800D0864("MTM_TRI_RES_ALIVE_RANK"));
    fn_800CB3A8(1.2f, 0.0f, 342f + x, 108f + y, 6, 1, 0, "%c", fn_80063568(gb1));
    fn_800CB3A8(1.0f, 0.0f, 94f + x, 144f + y, 1, 1, 0, fn_800D0864("MTM_TRI_RES_BTL_RANK"));
    fn_800CB3A8(1.2f, 0.0f, 182f + x, 140f + y, 6, 1, 0, "%c", fn_80063620(gb1));
    fn_800CB3A8(1.2f, 0.0f, 294f + x, 184f + y, 25, 1, 0, fn_800D0864("MTM_TRI_RES_TOTAL_RANK"));
    fn_800CB3A8(1.2f, 0.0f, 406f + x, 184f + y, 6, 1, 0, "%c", fn_8006376C(gb1));
    } else {
    gb2 = lbl_803CAB38;
    fn_800CB3A8(1.0f, 0.0f, 96f + x, 48f + y, 1, 1, 0, fn_800D0864("MTM_TRI_RES_COMP_TURN"));
    fn_800CB3A8(1.2f, 0.0f, 216f + x, 44f + y, 6, 1, 0, "%d", *(s16*)(gb2 + 0x12));
    fn_800CB3A8(1.0f, 0.0f, 94f + x, 80f + y, 1, 1, 0, "#C01%s   #C06%02d\x81\x46%02d\x81\x46%02d", fn_800D0864("MTM_TRI_RES_PLAYTIME"), h, m, s);
    fn_800CB3A8(1.0f, 0.0f, 94f + x, 112f + y, 1, 1, 0, fn_800D0864("MTM_TRI_RES_TACT_RANK"));
    r = (int)fn_800634D8(gb2); fn_800CB3A8(1.2f, 0.0f, 32.0f + (94f + x + fn_800CA3DC(fn_800D0864("MTM_TRI_RES_TACT_RANK"), -1, 1.0f)), 108f + y, 6, 1, 0, "%c", r);
    fn_800CB3A8(1.0f, 0.0f, 254f + x, 112f + y, 1, 1, 0, fn_800D0864("MTM_TRI_RES_ALIVE_RANK"));
    r = (int)fn_80063568(gb2); fn_800CB3A8(1.2f, 0.0f, 32.0f + (254f + x + fn_800CA3DC(fn_800D0864("MTM_TRI_RES_ALIVE_RANK"), -1, 1.0f)), 108f + y, 6, 1, 0, "%c", r);
    fn_800CB3A8(1.0f, 0.0f, 94f + x, 144f + y, 1, 1, 0, fn_800D0864("MTM_TRI_RES_BTL_RANK"));
    r = (int)fn_80063620(gb2); fn_800CB3A8(1.2f, 0.0f, 32.0f + (94f + x + fn_800CA3DC(fn_800D0864("MTM_TRI_RES_BTL_RANK"), -1, 1.0f)), 140f + y, 6, 1, 0, "%c", r);
    fn_800CB3A8(1.2f, 0.0f, 294f + x, 184f + y, 25, 1, 0, fn_800D0864("MTM_TRI_RES_TOTAL_RANK"));
    r = (int)fn_8006376C(gb2); fn_800CB3A8(1.2f, 0.0f, 32.0f + (294f + x + fn_800CA3DC(fn_800D0864("MTM_TRI_RES_TOTAL_RANK"), -1, 1.0f)), 184f + y, 6, 1, 0, "%c", r);
    }
    fn_801BCA5C(-2.0f);
    fn_801BCA5C(-1.0f);
    fn_801BCA94();
    switch (lbl_803CAB38[0x10]) {
    case 0x5B: nm = fn_800D0864("MTM_TRI_MAP1"); break;
    case 0x5C: nm = fn_800D0864("MTM_TRI_MAP2"); break;
    case 0x5D: nm = fn_800D0864("MTM_TRI_MAP3"); break;
    case 0x5E: nm = fn_800D0864("MTM_TRI_MAP4"); break;
    case 0x5F: nm = fn_800D0864("MTM_TRI_MAP5"); break;
    case 0x60: nm = fn_800D0864("MTM_TRI_MAP6"); break;
    }
    {
        s16 w = fn_800CA3DC(nm, -1, 1.0f);
        fn_800CB3A8(1.0f, 0.0f, 240.0f + x - w / 2, y - 12.0f, 1, 1, 0, nm);
    }
    fn_801BCA5C(5.0f);
}
}
