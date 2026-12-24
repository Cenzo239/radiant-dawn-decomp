/* Sprite sheets (spritesheet.h): the file with its texture and optional palette, the draws of one cell, and the icon of
 * a weapon type. First part of the original file 0x800CE018-0x800CFB0C; the rest is in fn_800CEB4C.cpp and
 * fn_800CF890.cpp. */
#include "game/rK_800CF8BC/types.h"
#include "game/rK_800CF8BC/spritesheet.h"

extern "C" {
struct TexInfo { u8 pad[4]; void* p4; };
void fn_800068A0(void*, const char*);
TexInfo* fn_80006A0C(void*, int);
void fn_80006A2C(void*);
void fn_80006A64(void*, void*, int);
void fn_80006B84(void*, void*, void*, int, int);
void fn_8023F1A0(const char*, int);
u16 fn_8030604C(void*);
void* fn_80079940(int, int);
void fn_80079978(void*);
void fn_80306018(void*, void*, int, u16);
u32 fn_80306040(void*);
f32 fn_8017F68C(int, f32, f32, f32, f32);
void fn_8007E154();
void fn_8007E164();
void fn_8007E174(void*, int);
void fn_8007E244(void*, void*, int, int);
void fn_8007E4E4(f32, f32, f32, f32);
void fn_800800D4(int);
void fn_80080308();
void fn_80080430(f32, f32, f32, f32, f32, f32);
void fn_800804F4(int);
void fn_800804D4(int, int, int, int);
void DCFlushRange(void*, u32);
s64 OSGetTime();
}

#pragma use_lmw_stmw off

extern "C" void fn_800CE018(SpriteSheet* p) {
    fn_8023F1A0(p->fileName(), 0x400);
}

extern "C" void fn_800CE04C(SpriteSheet* p) {
    if (p->file == 0) {
        fn_800068A0(p, p->fileName());
        if (fn_80006A0C(p->file, p->texture())->p4) {
            u16 n;
            void* m;
            p->hasTlut = 1;
            fn_80006B84(p->file, p->tex, p->tlut, 0, p->texture());
            n = fn_8030604C(p->tlut);
            m = fn_80079940(n * 2, 0x40);
            p->tint = (u16*)m;
            fn_80306018(p->tintTlut, m, 2, n);
        } else {
            u16* z = 0;
            p->hasTlut = (int)z;
            fn_80006A64(p->file, p->tex, p->texture());
            p->tint = z;
        }
    }
}

extern "C" void fn_800CE168(SpriteSheet* p) {
    p->free();
    p->load();
}

extern "C" void fn_800CE1B4(SpriteSheet* p) {
    if (p->file != 0) {
        fn_80006A2C(p);
        if (p->hasTlut) {
            fn_80079978(p->tint);
            p->tint = 0;
        }
    }
}

extern "C" void fn_800CE208(SpriteSheet* p, int x, int y, int k) {
    Colr c;
    *(u32*)&c = 0;
    p->drawTint(x, y, k, c);
}

static inline void blinkDraw(SpriteSheet* p, int x, int y, int k, int v) {
    Colr c = {v, v, v, 255};
    p->drawTint(x, y, k, c);
}

extern "C" void fn_800CE240(SpriteSheet* p, int x, int y, int k, int on, u32 a, int period) {
    if (on == 0) {
        p->draw(x, y, k);
    } else {
        int half = period >> 1;
        u32 t = (OSGetTime() / (*(u32*)0x800000F8 / 4 / 1000)) % period;
        int v;
        if (t < half) {
            v = fn_8017F68C(0, 0.0f, a, t, half);
        } else {
            v = fn_8017F68C(0, a, 0.0f, t - half, half);
        }
        blinkDraw(p, x, y, k, v);
    }
}

extern "C" void fn_800CE3C4(SpriteSheet* p, int x, int y, int frame, const Colr* c) {
    if (frame != 0) {
        fn_8007E154();
        if (p->hasTlut) {
            if (c->r == 0 && c->g == 0 && c->b == 0) {
                fn_8007E244(p->tex, p->tlut, 0, 0x11);
            } else {
                u16* src = (u16*)(fn_80306040(p->tlut) + 0x80000000);
                u16 n = fn_8030604C(p->tlut);
                u16 i;
                for (i = 0; i < n; i++) {
                    u16 s = src[i];
                    if (!(s & 0x8000)) {
                        p->tint[i] = s;
                    } else {
                        u16 r = (s & 0x7C00) >> 10;
                        u16 g = (s & 0x3E0) >> 5;
                        u16 b = s & 0x1F;
                        r += c->r >> 3;
                        if (r > 0x1F) r = 0x1F;
                        g += c->g >> 3;
                        if (g > 0x1F) g = 0x1F;
                        b += c->b >> 3;
                        if (b > 0x1F) b = 0x1F;
                        p->tint[i] = (g << 5) | (r << 10) | b | 0x8000;
                    }
                }
                DCFlushRange(p->tint, n * 2);
                fn_8007E244(p->tex, p->tintTlut, 0, 0x11);
            }
        } else {
            fn_8007E174(p->tex, 0x11);
        }
        fn_8007E164();
        {
            f32 h, u, v;
            int cw = p->drawW();
            int m = (frame - 1) % p->columns();
            u = m * cw;
            int ch = p->drawH();
            int n2 = (frame - 1) / p->columns();
            v = n2 * ch;
            fn_800800D4(1);
            h = p->drawH();
            fn_80080430(x, y, u, v, p->drawW(), h);
        }
        fn_80080308();
    }
}

extern "C" void fn_800CE6C8(SpriteSheet* p, f32 x, f32 y, int col, int frame) {
    if (frame != 0) {
        fn_8007E154();
        if (p->hasTlut) {
            fn_8007E244(p->tex, p->tlut, 0, 0x11);
        } else {
            fn_8007E174(p->tex, 0x11);
        }
        fn_8007E164();
        {
            f32 h, u, v;
            int cw = p->drawW();
            int m = (frame - 1) % p->columns();
            u = m * cw;
            int ch = p->drawH();
            int n2 = (frame - 1) / p->columns();
            v = n2 * ch;
            fn_800800D4(1);
            h = p->drawH();
            fn_80080430(x, y, u, v, p->drawW(), h);
        }
        fn_800804F4(col);
        fn_80080308();
    }
}

#if !TARGET_PC
/* .sdata2 order: 18.331657f and 24.0f (lbl_804CD710, lbl_804CD714) come right before the 1.0f of
   fn_800CE8D0 (lbl_804CD718), although their first loads are in fn_800CF8CC, far behind it (a
   function here that the link dropped must have made them, e.g. one that inlined that cell
   width). This dead helper (force_active off, dead-stripped; declared, so the TU generator
   keeps it) makes them here. */
extern "C" void fe10_sdata2_order_800CE8D0(void);
#pragma push
#pragma force_active off
extern "C" void fe10_sdata2_order_800CE8D0(void) { volatile float f; f = 18.331657f; f = 24.0f; }
#pragma pop
#endif

extern "C" void fn_800CE8D0(SpriteSheet* p, f32 x, f32 y, f32 z, int a, int t, int frame) {
    if (frame != 0) {
        fn_8007E154();
        fn_8007E4E4(x, y, z, 1.0f);
        fn_8007E174(p->tex, t);
        fn_8007E164();
        {
            f32 h, u, v;
            int cw = p->drawW();
            int m = (frame - 1) % p->columns();
            u = m * cw;
            int ch = p->drawH();
            int n2 = (frame - 1) / p->columns();
            v = n2 * ch;
            fn_800800D4(1);
            h = p->drawH();
            fn_80080430(0.0f, 0.0f, u, v, p->drawW(), h);
        }
        fn_800804D4(0xFF, 0xFF, 0xFF, a);
        fn_80080308();
    }
}

/* Weapon type -> cell of its icon in lbl_803E7290. */
extern "C" int fn_800CEABC(u32 k) {
    switch (k) {
    case 0: return 9;
    case 4: return 0xD;
    case 1: return 0xA;
    case 2: return 0xB;
    case 3: return 0xC;
    case 6: return 0x10;
    case 7: return 0x12;
    case 8: return 0x11;
    case 9: return 0x13;
    case 10: return 0x14;
    case 11: return 0xF;
    case 5: return 0xE;
    case 13: return 0xC;
    default: return 0;
    }
}
