/* fn_801C336C: unit info page: item list (six rows with icon, name, uses) and the biorhythm-style gauge.
   Register colouring: `34.0f + y` is written inside both loops (hoisted temp, not a local), the gauge call and the
   item loop are inlines so their pointers are coloured before the sprite helpers' archive pointer, and the loop
   counter is a function-level int passed to Items by reference. */
#include "game/rF_8017F400/drawinl.h"
#include "game/rF_8017F400/uinfo_str.h"
#pragma pool_strings on
#pragma readonly_strings on
#pragma auto_inline off
extern "C" {
class IconFont {
public:
    u8 pad[0x44];
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void draw(int x, int y, int id);
};
struct Item { u8 pad[0x1E]; u8 x1E; u8 x1F; };
struct Slot { Item* x0; u8 p4; u8 x5_0 : 6; u8 b1 : 1; u8 b0 : 1; };
struct Pn { u8 p0[0x24]; f32 x24, x28; Slot* s[6]; u8* x44; };
extern u8 lbl_803E7290[];
extern u8 lbl_803E72D8[];
extern const char* fn_80127A90(u8*);
extern int fn_8011B8A4(u8*);
extern void fn_801C3AB4(const char*, f32, f32, f32);
extern const char* fn_8011A054(Item*);

static inline void Gauge(const char* s, u8* u, f32 x, f32 y) { fn_801C3AB4(s, 20.0f + x, 32.0f + y, fn_8011B8A4(u + 0x12C)); }
static inline void Item(Slot* v, int& ofs, f32 xa, f32 ry2) {
    if (v) {
        if (*((u8*)v + 5) & 1) {
            f32 ix;
            if (fn_801D09F0()) ix = 3.0f + xa; else ix = xa;
            ((IconFont*)lbl_803E7290)->draw((int)ix, (int)(2.0f + ry2), 0x59);
        }
        ((IconFont*)lbl_803E72D8)->draw((int)(25.0f + xa), (int)ry2, v->x0->x1F);
        FontReset();
        fn_800CB3A8(1.0f, 0.0f, 60.0f + xa, 2.0f + ry2, 1, 1, 0, fn_8011A054(v->x0));
        {
        int b = v->b1;
        if (b ? 0 : v->x0->x1E) {
            fn_800CB3A8(1.0f, 0.0f, 166.0f + xa, 2.0f + ry2, 1, 1, 0, "%2d", b ? 0 : v->x0->x1E);
        }
        }
        ofs += 0x20;
    }
}
static inline void Items(Pn* p, f32 xa, f32 y, int& i) {
    int ofs;
    f32 ry2;
    for (i = 0, ofs = 0; i < 6; i++) {
        ry2 = 34.0f + y + (f32)ofs;
        Item(p->s[i], ofs, xa, ry2);
    }
}
void fn_801C336C(Pn* p) {
    int i;
    u8* u;
    f32 k, xa, x0, ry, x, y;
    x = p->x24;
    y = p->x28;
    u = p->x44;
    SetScale(-1.0f);
    Hdr(0x1C, 182.0f + x, 12.0f + y);
    Gauge(fn_80127A90(u), u, x, y);
    x0 = 152.0f + x;
    for (i = 0; i < 6; i++) {
        ry = 34.0f + y + (f32)(i * 0x20);
        k = 171.0f;
        Bar(0xA0, 12.0f + x0, 19.0f + ry, k, 9);
    }
    SetScale(-1.0f);
    FontReset();
    xa = 144.0f + x;
    Items(p, xa, y, i);
    SetScale(2.0f);
}
}
