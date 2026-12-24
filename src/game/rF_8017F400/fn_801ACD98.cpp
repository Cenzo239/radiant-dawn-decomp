/* The terrain window: the numbers of a terrain, the ranking of the four sides, the script of the process and what it
 * draws. */
#include "game/rF_8017F400/u_801ABC34.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D57C), the rank names of fn_801ACB9C are .sdata2 */
extern "C" {
typedef struct GXColor2 { u8 r, g, b, a; } GXColor2;
extern u8* fn_800CD204(int);
extern void fn_801BC88C(void* a, int b, GXColor2 c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern int fn_801D09F0(void); /* flag lbl_804CB9F0: the pictures are drawn narrower */
extern void fn_8007E154(void);
extern void fn_8007E164(void);
#if TARGET_PC
extern FE10_PROTO void fn_8007E174(p32arg, int);
#else
extern void fn_8007E174(int, int);
#endif
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E7DC(int);
extern void fn_8007E7F4(void);
extern void fn_801BCA94(void);
extern void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern void fn_800CB278(s16, s16, int, const char*, ...);
extern int fn_800CA3DC(const char*, int, f32); /* width of a text */
extern const char* fn_800D0864(const char*);   /* text of a message */
extern void fn_800D0AE4(int, int);             /* a number for it */
extern int fn_80291188(const char*, const char*);
extern char* strcpy(char*, const char*);
extern int fn_80290DDC(char*, const char*, ...);

static inline void Ico(void* tex, int tile, int x, int y, f32 ofs, f32 sc) {
    fn_801BC88C(tex, tile, *(GXColor2*)fn_800CD204(1), 0x11, 0, (f32)x + ofs, y + 2, (f32)x + ofs + 16.0f * sc, y + 0x12, 0.0f, 0.0f, 16.0f, 16.0f);
}
void fn_801ABC34(void* tex, TerInfo* p, int x, int y) {
    f32 sc, ofs;
    char b0[8], b1[8], b2[8];
    if (fn_801D09F0() == 0) { sc = 1.0f; ofs = 0.0f; }
    else { sc = 0.764f; ofs = 3.0f; }
    Ico(tex, 0xB, x, y, ofs, sc);
    Ico(tex, 0xC, x + 0x22, y, ofs, sc);
    Ico(tex, 0xD, x + 0x44, y, ofs, sc);
    fn_8007E154();
    fn_8007E174(0, 0x13);
    fn_8007E164();
    if (p != 0) {
        if (p->bonus->flags & 1) {
            strcpy(b0, "--");
            strcpy(b1, "--");
            strcpy(b2, "--");
        } else {
            fn_80290DDC(b0, "%d", p->bonus->a);
            fn_80290DDC(b1, "%d", p->bonus->b);
            fn_80290DDC(b2, "%d", p->bonus->c);
        }
    } else {
        strcpy(b0, "??");
        strcpy(b1, "??");
        strcpy(b2, "??");
    }
    fn_800CB3A8(0.75f, 0.0f, x + 0x1C - fn_800CA3DC(b0, -1, 1.0f) / 2, y, 6, 0, 0, b0);
    fn_800CB3A8(0.75f, 0.0f, x + 0x3C - fn_800CA3DC(b1, -1, 1.0f) / 2, y, 6, 0, 0, b1);
    fn_800CB3A8(0.75f, 0.0f, x + 0x60 - fn_800CA3DC(b2, -1, 1.0f) / 2, y, 6, 0, 0, b2);
}

extern u32 lbl_803CB860[]; /* points of the four sides */
void fn_801ACB9C(void) {
    u8* pc;
    int* pv;
    const char** pt;
    int* pi;
    int y;
    int i;
    int sw;
    int j;
    int v[4];
    int idx[4];
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 105.0f, 1.0f);
    fn_8007E174(0, 0x13);
    fn_8007E164();
    idx[0] = 0; v[0] = lbl_803CB860[0];
    idx[1] = 1; v[1] = lbl_803CB860[1];
    idx[2] = 2; v[2] = lbl_803CB860[2];
    idx[3] = 3; v[3] = lbl_803CB860[3];
    sw = 1;
    while (sw != 0) {
        sw = 0;
        for (j = 0; j < 3; j++) {
            if (v[j] < v[j + 1]) {
                int a = v[j], b = v[j + 1];
                int c = idx[j], d = idx[j + 1];
                sw = 1;
                v[j + 1] = a; v[j] = b; idx[j + 1] = c; idx[j] = d;
            }
        }
    }
    {
#pragma pool_strings off
    const char* tb[4] = {"1st", "2nd", "3rd", "4th"};
#pragma pool_strings on
    u8 cl[4] = {7, 3, 4, 6};
    pv = v; pt = tb; pi = idx;
    y = 0x98;
    for (i = 0; i < 4; i++, y += 0x14, pv++, pt++, pi++) {
        if (*pv < 0) break;
        fn_800CB278(0x10, y, 1, "#O%s", *pt);
        fn_800CB278(0x30, y, cl[*pi], "#O%4d", *pv);
    }
    }
}

/* The process (its functions are in fn_801AD0D0.cpp; format: rJ_800799AC/NOTES.md). The lower half of a command word is
 * its opcode, the upper half its argument:
 *   0x2003 name of the process          0x2004 call when the process ends
 *   0x1007 end if it runs already       0x200F call
 *   0x1001 label                        0x201A call every frame, until fn_80083B78 or a jump (fn_80083DC4)
 *   0x100A wait one frame               0x100B wait until fn_80083B78 or a jump
 *   0x100C goto                         0      end
 * The original file defines it after fn_801ACB9C: the name lies between that function's table of rank names and the
 * string pool. */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off
void* lbl_803891A4[] = {
    (void*)0x2003, (void*)"E_TerInfo",
    (void*)0x1007,
    (void*)0x2004, (void*)fn_801AD208, /* frees the pictures */
    (void*)0x200F, (void*)fn_801AD11C, /* sets it up, hidden */
    (void*)0x100A,
    (void*)0x1001,                     /* 0: waits for a jump */
    (void*)0x100B,
    (void*)0x00011001,                 /* 1 (fn_801AD434): comes in */
    (void*)0x201A, (void*)fn_801AD21C,
    (void*)0x100C,
    (void*)0x00021001,                 /* 2 (fn_801AD46C): goes out */
    (void*)0x201A, (void*)fn_801AD304,
    (void*)0x100C,
    (void*)0x00031001,                 /* 3 (fn_801AD4A4): there at once */
    (void*)0x200F, (void*)fn_801AD3E4,
    (void*)0x100C,
    (void*)0x00041001,                 /* 4 (fn_801AD4DC): away at once */
    (void*)0x200F, (void*)fn_801AD400,
    (void*)0x100C,
    0,
};
#pragma pop
#endif

typedef struct LFlags { u32 a : 5; u32 b : 1; u32 c : 24; u32 d : 2; } LFlags;
extern u8 lbl_803CAB38[]; /* the save: +0x12 turn, +0xC2 enemies defeated */
extern LFlags* fn_80060728(void*);
extern const char* fn_8006233C(void*, int); /* a goal of the chapter */
static inline void Cap(const char* s, int a, f32 x, f32 y) {
    fn_8007E154();
    fn_8007E4E4(x, y - 7.0f, 104.0f, 1.0f);
    fn_8007E7DC((u8)a);
    fn_8007E164();
    fn_801BCA94();
    fn_800CB3A8(1.0f, 0.0f, 0xC, 0xC, 1, 0, 1, s);
    fn_8007E7F4();
}
void fn_801ACD98(TerWin* d) {
    int i;
    int k;
    int a;
    const char* s;
    f32 ox;
    f32 oy;
    if (d->alpha != 0 && d->arch != 0) {
        if (fn_80060728(lbl_803CAB38)->b == 1) return;
        a = d->alpha * 2;
        if (a > 0xFF) a = 0xFF;
        fn_801AC084(d, d->arch, a, 24.0f + d->x, 24.0f + d->y);
        k = 0x6B;
        for (i = 0; i < 3; i++, k += 0x24) {
            s = fn_8006233C(lbl_803CAB38, i);
            if (s == 0 || fn_80291188(s, "") == 0) break;
            fn_801AC8BC(d->arch, a, s, i, 24.0f + d->x, d->y + k);
            fn_801AC7AC(d->arch, (fn_800CA3DC(s, -1, 1.0f) + 7) / 8, a, d->x, d->y + k);
        }
        if (d->enemies != 0) {
            oy = d->y + k;
            ox = 24.0f + d->x;
            fn_800D0AE4(0, d->enemies - *(s16*)(lbl_803CAB38 + 0xC2));
            s = fn_800D0864("MW_\x8E\x63\x82\xE8"); /* MW_nokori: how many are left */
            Cap(s, a, ox, oy);
            { int nn = fn_800CA3DC(s, -1, 1.0f); fn_801AC7AC(d->arch, (nn + 7) / 8, a, d->x, d->y + k); }
            k += 0x24;
        }
        if (*(s16*)(lbl_803CAB38 + 0x12) != 0) {
            fn_801AC7AC(d->arch, 0x10, a, d->x, d->y + k);
            fn_801AC9D8(d->arch, *(s16*)(lbl_803CAB38 + 0x12), a, 24.0f + d->x, d->y + k);
        }
        if (fn_80060728(lbl_803CAB38)->d == 2) fn_801ACB9C();
        fn_8007E7F4();
    }
}
}
