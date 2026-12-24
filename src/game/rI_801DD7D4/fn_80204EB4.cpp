/* fn_80204EB4: draw of the weapon-type tab strip (8 icons, the selected one lit) followed by the
 * selected type's name centred in the remaining width. Same shape as fn_802117F8 (fn_802114BC.cpp).
 * Lever: the text width `tw` and the x position `px` as named locals (colours `w` before `o`). */
#include "game/rI_801DD7D4/types.h"
extern "C" {
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E174(int, u16);
void fn_8007E720(f32);
void fn_801D820C(s16, s16, int, int, int, int);
void fn_801D855C(s16, s16, s16, int);
int fn_800CB0FC(int, f32);
int fn_800CA3DC(const char*, int, f32);
const char* fn_800D0864(const char*);
void fn_800CB3A8(s16, s16, int, int, int, const char*, f32, f32, ...);
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern char lbl_804CAA00[8], lbl_804CA9F8[8], lbl_804CA9F0[8], lbl_804CA9E8[8], lbl_804CA9E0[8], lbl_804CA9D8[8], lbl_804CA9D0[8], lbl_804CA9C8[8], lbl_804CA9C0[8];
#else
/* Message names of the weapon types. The original function is probably an inline one: the compiler makes the strings of
   those writable objects of their own, outside the string pool, and writes the last one first. */
#pragma push
#pragma explicit_zero_data on /* keeps the "" in .sdata */
char lbl_804CA9C0[] = "";
#pragma pop
char lbl_804CA9C8[] = "MIK_ITM"; /* items */
char lbl_804CA9D0[] = "MIK_RD";  /* staves */
char lbl_804CA9D8[] = "MIK_MG";  /* magic */
char lbl_804CA9E0[] = "MIK_KN";  /* knives */
char lbl_804CA9E8[] = "MIK_BW";  /* bows */
char lbl_804CA9F0[] = "MIK_AX";  /* axes */
char lbl_804CA9F8[] = "MIK_LA";  /* lances */
char lbl_804CAA00[] = "MIK_SW";  /* swords */
#endif
}
struct Nd { u8 p[8]; void* x8; };
struct Ctx { u8 p[0x2d]; u8 x2d, x2e; u8 p2f[5]; int x34; Nd* x38; };
struct Tab {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(Ctx*);
    u8 p4[6];
    s16 xa, xc, xe, x10, x12, x14, x16, x18;
    u8 p1a[0x38 - 0x1a];
    u32 x38;
    void* x3c;
    int x40;
};
extern "C" void fn_80204EB4(Tab* o, Ctx* a) {
    const char* s;
    int t;
    int w;
    int i;
    f32 x, y;
    o->v18(a);
    x = 0.0f;
    y = x;
    f32 st = 20.0f;
    for (i = 0; i < 8; i++) {
        fn_8007E154();
        fn_8007E720(0.01f);
        fn_8007E164();
        {
            int k;
            switch (i) {
            case 0: k = 0xb; break;
            case 1: k = 0xc; break;
            case 2: k = 0xd; break;
            case 3: k = 0xe; break;
            case 4: k = 0xf; break;
            case 5: k = 0x10; break;
            case 6: k = 0x16; break;
            case 7: k = 0x17; break;
            default: k = 0xb; break;
            }
            int sel = 0;
            BOOL ok = 0;
            if (a->x2d == 0 && a->x2e == 0 && o->x3c != NULL) ok = 1;
            if (ok) {
                void* c = o->x3c;
                if ((a->x34 != 0 ? a->x38->x8 : NULL) == c) sel = 1;
            }
            fn_801D820C(x, y, k, i == o->x40, sel, 0x10);
        }
        x += st;
    }

    {
    w = (int)((s16)(o->xe - o->xa) - x);
    t = (s16)(o->x18 - o->x14);
    t = (t - fn_800CB0FC(-1, 1.0f)) >> 1;
    fn_8007E154();
    fn_8007E174(0, o->x38 | 3);
    fn_8007E164();
    switch (o->x40) {
    case 0: s = fn_800D0864(lbl_804CAA00); break;
    case 1: s = fn_800D0864(lbl_804CA9F8); break;
    case 2: s = fn_800D0864(lbl_804CA9F0); break;
    case 3: s = fn_800D0864(lbl_804CA9E8); break;
    case 4: s = fn_800D0864(lbl_804CA9E0); break;
    case 5: s = fn_800D0864(lbl_804CA9D8); break;
    case 6: s = fn_800D0864(lbl_804CA9D0); break;
    case 7: s = fn_800D0864(lbl_804CA9C8); break;
    default: s = lbl_804CA9C0; break;
    }
    {
    int tw = fn_800CA3DC(s, -1, 0.8f);
    int d = ((s16)w - tw) >> 1;
    s16 px = (int)(x + d);
    fn_800CB3A8(px, y + t - 1.0f, 1, 1, 0, s, 0.8f, 0.0f);
    }
    fn_801D855C(x, y, w, 0x10);
    }
}
