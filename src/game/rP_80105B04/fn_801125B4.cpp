/* fn_801125B4: the colour of a slot, its own one or the one of its item kind. */
#include "game/rP_80105B04/rp.h"
struct Color { u8 r, g, b, a; };
struct IT { u8 pad[0x2C]; u8 kind; };
struct CS { IT* item; u8 uses; u8 f80 : 1; u8 f40 : 1; u8 f20 : 1; u8 f10 : 1; u8 f08 : 1; u8 f04 : 1; u8 f02 : 1; u8 f01 : 1; char name[0x18]; s8 mt, hit, crt, wt; Color col; };
extern "C" {
extern Color lbl_804CDC40;
const Color* fn_80108774(CS* s);
static inline const Color* T1() { Color t = lbl_804CDC40; return &t; }
static inline const Color* T2() { return T1(); }
#pragma auto_inline off
static inline const Color* A0(CS* s) { if (s->f20) { return fn_80108774(s); } { Color t = lbl_804CDC40; return &t; } }
static inline const Color* A1(CS* s) { if (s->f20) { if (s->f20) return &s->col; return A0(s); } return T1(); }
static inline const Color* A2(CS* s) { if (s->f20) { if (s->f20) return &s->col; return A1(s); } return T2(); }
static inline const Color* A3(CS* s) { if (s->f20) { if (s->f20) return &s->col; return A2(s); } { Color t = lbl_804CDC40; return &t; } }
static inline const Color* A4(CS* s) { if (s->f20) { if (s->f20) return &s->col; return A3(s); } { Color t = lbl_804CDC40; return &t; } }
static inline const Color* A5(CS* s) { if (s->f20) { if (s->f20) return &s->col; return A4(s); } { Color t = lbl_804CDC40; return &t; } }
static inline const Color* Ax(CS* s) { if (s->f20) return &s->col; return A5(s); }
/* The colours of the item kinds, in kind order. As inlines ahead of the function their
   initialisers come before the one of the result in .sdata2 (lbl_804CDC68), as in the DOL. */
static inline Color Kind0() { Color t = {0x80, 0x80, 0x80, 0xFF}; return t; }
static inline Color Kind1() { Color t = {0, 0, 0, 0x80}; return t; }
static inline Color Kind2() { Color t = {0xFF, 0x20, 0x20, 0xFF}; return t; }
static inline Color Kind3() { Color t = {0x20, 0xFF, 0x20, 0xFF}; return t; }
static inline Color Kind4() { Color t = {0x20, 0x20, 0xFF, 0xFF}; return t; }
static inline Color Kind5() { Color t = {0x80, 0x80, 0x20, 0xFF}; return t; }
static inline Color Kind6() { Color t = {0x80, 0x20, 0x80, 0xFF}; return t; }
static inline Color Kind7() { Color t = {0x80, 0x40, 0x20, 0xFF}; return t; }
static inline Color Kind8() { Color t = {0x20, 0x80, 0x80, 0xFF}; return t; }
Color fn_801125B4(CS* s) {
    Color c = {0x80, 0x80, 0x80, 0xFF};
    if (s->f20) { c = *Ax(s); } else {
        switch (s->item ? s->item->kind : 0) {
        case 0: c = Kind0(); break;
        case 1: c = Kind1(); break;
        case 2: c = Kind2(); break;
        case 3: c = Kind3(); break;
        case 4: c = Kind4(); break;
        case 5: c = Kind5(); break;
        case 6: c = Kind6(); break;
        case 7: c = Kind7(); break;
        case 8: c = Kind8(); break;
        }
    }
    return c;
}
}
