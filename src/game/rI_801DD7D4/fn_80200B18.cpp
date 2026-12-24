/* fn_80200B18: draw of the two-line price / funds box (label, amount or dashes, unit).
 * Sibling of fn_802007E4: same declaration order, repeated right-edge expressions, fn_800CA3DC returning s16. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/shopinfo_str.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E174(int, u32);
void fn_8007E720(f32);
int fn_800CB0FC(f32, int);
const char* fn_800D0864(const char*);
s16 fn_800CA3DC(f32, const char*, int);
void fn_800CB278(int, int, int, const char*, ...);
void fn_801E6DA0(int, int, int, const char*, ...);
void fn_800800D4(int);
void fn_80080308(void);
void fn_80080508(C4*);
void fn_80080B00(int, void*, f32);
C4* fn_800CD204(int);
void fn_80176F7C(int, int, int, int, int);
int fn_800626E0(void*);
extern char lbl_803CAB38[];
}
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; int a40; int a44;
};
static inline void numStyle() {
    fn_800800D4(5);
    {
        C4 k;
        C4* p = fn_800CD204(0x1f);
        k.r = p->r; k.g = p->g; k.b = p->b; k.a = p->a;
        fn_80080508(&k);
    }
    fn_80080B00(1, fn_800CD204(0x2a), 1.0f);
}
extern "C" void fn_80200B18(MV* o, void* c) {
    int x;
    int y;
    const char* s;
    const char* s2;
    int y2;
    int w2;
    const char* s0;
    int w1;
    o->v18(c);
    {
        int t = 0x1c - fn_800CB0FC(1.0f, -1);
        y = ((t + 0xc) >> 1) + o->ty;
    }
    x = o->tx + 0x16;
    fn_8007E154();
    fn_8007E720(-1.0f);
    fn_8007E174(0, (u16)(o->flags | 3));
    fn_8007E164();
    s0 = fn_800D0864("MESS_SHOPINFO_GOLD");
    w1 = fn_800CA3DC(1.0f, s0, -1);
    fn_800CB278((s16)x, (s16)y, 0x1e, fn_800D0864("MESS_SHOPINFO_COST"));
    fn_800CB278((s16)((s16)x + 0xb8 - w1), (s16)y, 0x1e, s0);
    if (o->a44 >= 0) {
        numStyle();
        fn_80176F7C((s16)x + 0xb0 - w1, (s16)y, 0, 0, o->a44);
        fn_80080308();
    } else {
        int dw;
        s = SHOPINFO_NONE;
        dw = fn_800CA3DC(1.0f, s, -1);
        fn_801E6DA0((s16)((s16)x + 0xb0 - w1 - dw), (s16)y, 0x1f, s);
    }
    y2 = y + 0x1c;
    s2 = fn_800D0864("MESS_SHOPINFO_GOLD");
    w2 = fn_800CA3DC(1.0f, s2, -1);
    fn_800CB278((s16)x, (s16)y2, 0x1e, fn_800D0864("MESS_SHOPINFO_MONEY"));
    fn_800CB278((s16)((s16)x + 0xb8 - w2), (s16)y2, 0x1e, s2);
    numStyle();
    fn_80176F7C((s16)x + 0xb0 - w2, (s16)y2, 0, 0, fn_800626E0(lbl_803CAB38));
    fn_80080308();
}
