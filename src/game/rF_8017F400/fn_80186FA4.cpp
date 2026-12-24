/* Config menu: clip callback, line draw and frame draw.
 * fn_80186F8C is the first function of the original file 0x80186F8C..0x801912E0, whose table of options is defined here
 * once, before it; the other functions of the file see it through u_80186F8C.h. */
#include "game/rF_8017F400/u_80186F8C.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036C0A8) */
extern "C" {
typedef struct GXColor2 { u8 r,g,b,a; } GXColor2;
typedef struct TexH { u16 x0, x2; } TexH;
typedef struct Cfg { u8 pad[0x30]; void* arch; u8 x34; u8 pad35[7]; f32 x3c; u8 pad40[8]; u8 x48; u8 pad49[0x58-0x49]; int x58; int x5C; void* x60; u8 pad64[0x7D-0x64]; u8 x7D[1]; } Cfg;
extern void fn_803080DC(int x, int y, int w, int h); /* GXSetScissor */
extern void fn_8007E154(void);
extern void fn_8007E164(void);
#if TARGET_PC
extern FE10_PROTO void fn_8007E174(p32arg, int);
#else
extern void fn_8007E174(int, int);
#endif
extern void fn_800800D4(int);
extern void fn_80080388(f32, f32, f32, f32);
extern void fn_800804D4(u8, u8, u8, u8);
extern void fn_80080578(int);
extern void fn_80080308(void);
extern void fn_8007E7DC(int);
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void* fn_80006A0C(void*, int);
extern u8* fn_800CD204(int);
extern void fn_801BC88C(void* a, int b, GXColor2* c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern void fn_801BCA5C(f32);
extern void fn_801BCA94(void);
extern const char* fn_800D0864(const char*);
extern int fn_800CA3DC(const char*, int, f32);
extern void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern void fn_8018732C(Cfg*);
extern void fn_8018E6B0(Cfg*);
extern int fn_80290DDC(char*, const char*, ...);
extern void fn_801C6D9C(char*, int, int, int);
extern void fn_80179888(void*, int);
extern void fn_80179A84(void*);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off /* each string of the table is an object of its own, not part of the functions' pool */
/* The options, in the order of the screen */
ConfigItem lbl_803881E8[29] = {
    { CFG_ANIM, 1, 1, 1, 1, "MCFG_ANIM", "MCFG_ANIM_EX" },
    { CFG_BTLCAM, 1, 1, 0, 0, "MCFG_BTLCAM", "MCFG_BTLCAM_EX" },
    { CFG_GAMESPEED, 1, 1, 0, 0, "MCFG_GAMESPEED", "MCFG_GAMESPEED_EX" },
    { CFG_MESSSPEED, 1, 1, 0, 0, "MCFG_MESSSPEED", "MCFG_MESSSPEED_EX" },
    { CFG_GRID, 1, 1, 0, 0, "MCFG_GRID", "MCFG_GRID_EX" },
    { CFG_TERWIN, 1, 1, 0, 0, "MCFG_TERWIN", "MCFG_TERWIN_EX" },
    { CFG_UNITWIN, 1, 1, 0, 0, "MCFG_UNITWIN", "MCFG_UNITWIN_EX" },
    { CFG_BTLWIN, 1, 1, 0, 0, "MCFG_BTLWIN", "MCFG_BTLWIN_EX" },
    { CFG_CTRLINFO, 1, 1, 0, 0, "MCFG_CTRLINFO", "MCFG_CTRLINFO_EX" },
    { CFG_HP_GAUGE, 1, 1, 0, 0, "MCFG_HP_GAUGE", "MCFG_HP_GAUGE_EX" },
    { CFG_UNITMASK, 1, 1, 0, 0, "MCFG_UNITMASK", "MCFG_UNITMASK_EX" },
    { CFG_UNITCIRCLE, 1, 1, 0, 0, "MCFG_UNITCIRCLE", "MCFG_UNITCIRCLE_EX" },
    { CFG_HELP, 1, 1, 0, 0, "MCFG_HELP", "MCFG_HELP_EX" },
    { CFG_ACHIEVE, 0, 1, 0, 0, "MCFG_ACHIEVE", "MCFG_ACHIEVE_EX" },
    { CFG_REMOTE_DIR, 1, 1, 0, 0, "MCFG_REMOTE_DIR", "MCFG_REMOTE_DIR_EX" },
    { CFG_RUMBLE, 1, 1, 0, 0, "MCFG_RUMBLE", "MCFG_RUMBLE_EX" },
    { CFG_CAMUD, 1, 1, 0, 0, "MCFG_CAMUD", "MCFG_CAMUD_EX" },
    { CFG_CAMLR, 1, 1, 0, 0, "MCFG_CAMLR", "MCFG_CAMLR_EX" },
    { CFG_WIDE, 0, 0, 0, 0, "MCFG_WIDE", "MCFG_WIDE_EX" },
    { CFG_ADJUST, 1, 1, 1, 0, "MCFG_ADJUST", "MCFG_ADJUST_EX" },
    { CFG_AUTOCUR, 1, 1, 0, 0, "MCFG_AUTOCUR", "MCFG_AUTOCUR_EX" },
    { CFG_AUTOTURNEND, 1, 1, 0, 0, "MCFG_AUTOTURNEND", "MCFG_AUTOTURNEND_EX" },
    { CFG_TALKSFX, 1, 1, 0, 0, "MCFG_TALKSFX", "MCFG_TALKSFX_EX" },
    { CFG_SND_OUTPUT, 1, 1, 1, 0, "MCFG_SND_OUTPUT", "MCFG_SND_OUTPUT_EX" },
    { CFG_BGM, 1, 1, 1, 0, "MCFG_BGM", "MCFG_BGM_EX" },
    { CFG_SE, 1, 1, 1, 0, "MCFG_SE", "MCFG_SE_EX" },
    { CFG_ENV, 1, 1, 1, 0, "MCFG_ENV", "MCFG_ENV_EX" },
    { CFG_VOICE, 1, 1, 1, 0, "MCFG_VOICE", "MCFG_VOICE_EX" },
    { CFG_DEFAULT, 1, 1, 0, 0, "MCFG_DEFAULT", "MCFG_DEFAULT_EX" },
};
#pragma pop
#endif

/* Draw callback: clips what follows to r (fn_8018732C, for the list) */
void fn_80186F8C(void* p, ClipRect* r) {
    fn_803080DC(r->x, r->y, r->w, r->h);
}

void fn_80186FA4(f32 x0, f32 y0, f32 x1, f32 y1, const GXColor2* c) {
    fn_8007E154();
    fn_8007E174(0, 0x12);
    fn_8007E164();
    if (x0 > x1) {
        f32 ty, tx; tx = x0; ty = y0;
        x0 = x1; y0 = y1; x1 = tx; y1 = ty;
    }
    fn_800800D4(4);
    fn_80080388(x0, y0, x1 - x0, y1 - y0);
    fn_800804D4(c->r, c->g, c->b, c->a);
    fn_80080578(0);
    fn_80080308();
}
static inline void Dr2(void* arch, int tile, GXColor2* c, GXColor2* t, f32 x1, f32 y1, f32 x2, f32 y2, u16 th, u16 tw) {
    *(u32*)t = *(u32*)c;
    fn_801BC88C(arch, tile, t, 0x11, 0, x1, y1, x2, y2, 0.0f, 0.0f, tw, th);
}
static inline ConfigItem* EntAt(int k) { ConfigItem* p; if (k < 0) return 0; p = &lbl_803881E8[k]; if (k >= 0x1D) p = 0; return p; }
void fn_8018708C(Cfg* c) {
    GXColor2 kt;
    GXColor2 k;
    if (c->x34 & 1) return;
    c->x58 = -1;
    c->x5C = -1;
    fn_8007E154();
    fn_8007E7DC(0xff);
    fn_8007E4E4(0.0f, 0.0f, 140.0f, 1.0f);
    fn_8007E164();
    {
    u16 w;
    u16 h;
    void* arch = c->arch;
    TexH** t = (TexH**)fn_80006A0C(arch, 0);
    w = (*t)->x2; h = (*t)->x0;
    u8* pp = fn_800CD204(1);
    k.r = pp[0]; k.g = pp[1]; k.b = pp[2]; k.a = 0xFF;
    TexH** t2 = (TexH**)fn_80006A0C(arch, 0);
    {f32 x=0.0f; f32 y=0.0f; Dr2(arch, 0, &k, &kt, x, y, x + (f32)w, y + (f32)h, (*t2)->x0, (*t2)->x2);}
    }
    fn_801BCA5C(-1.0f);
    {
    const char* s = fn_800D0864(EntAt(c->x7D[c->x48])->help);
    int w;
    fn_801BCA94();
    w = fn_800CA3DC(s, -1, 0.9f) / 2;
    fn_800CB3A8(0.9f, 0.0f, 0x130 - w, 0x42, 1, 0, 0, s);
    }
    fn_801BCA5C(1.0f);
    fn_8018732C(c);
    fn_801BCA5C(-5.0f);
    {
    char b[0x80];
    fn_80290DDC(b, "%s %s %s", fn_800D0864("MCFG_SELE_ITEMS"), fn_800D0864("MCFG_SELE_CONTENTS"), fn_800D0864("MCFG_RETURN"));
    fn_801C6D9C(b, 0xff, 0xff, 0);
    }
    fn_801BCA5C(5.0f);
    fn_8018E6B0(c);
    {f32 a=c->x3c; fn_80179888(c->x60, (int)(32.0f * a));}
    fn_80179A84(c->x60);
    fn_8007E154();
    fn_8007E7DC(0xff);
    fn_8007E164();
}
}
