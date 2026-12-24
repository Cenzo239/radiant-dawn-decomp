/* Message log: draw a yell (Msg.b4248), fn_8014FF44: the faces and names of its speakers and the text in their
   colours. fn_8014FC6C draws the log of the talks. */
#include "game/rM_8014C9F8/u_8014EE28.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80369FE8) */

/* Scaffolding, not game code: the strings that the functions before this one put in the pool. */
#pragma push
#pragma force_active off
void StringPool_8014FA18(const char** p) {
    p[0] = "-F*\x81\x40";
    p[1] = "-F*";
    p[2] = " ";
    p[3] = "FID_";
}
#pragma pop

extern "C" {
extern YellFaces lbl_80369E70; /* .rodata; not declared const, see u_8014EE28.h */

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Color lbl_80386D90[];
#else
/* Text colours. The first character of a line of a yell is the digit of its colour. */
Color lbl_80386D90[10] = {
    {0xAF, 0xAF, 0xAF, 0xFF},
    {0xAF, 0xAF, 0xFF, 0xFF},
    {0xFF, 0xAF, 0xAF, 0xFF},
    {0xFF, 0xAF, 0xFF, 0xFF},
    {0xAF, 0xFF, 0xAF, 0xFF},
    {0xAF, 0xFF, 0xFF, 0xFF},
    {0xFF, 0xFF, 0xAF, 0xFF},
    {0xFF, 0xFF, 0xFF, 0xFF},
    {0xFF, 0xD7, 0xAF, 0xFF},
    {0xEB, 0xC3, 0x9B, 0xFF},
};
#endif

extern void fn_8014FC58(void);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_800800D4(int);
extern void fn_80080388(f32, f32, f32, f32);
extern void fn_80080308(void);
extern void fn_8007E7DC(u8);
extern void fn_8007E174(void*, int);
extern void fn_800803F0(f32, f32, f32, f32);
extern void fn_800804D4(int, int, int, int);
#if TARGET_PC
extern FE10_PROTO void fn_8007E74C(ptr32<const void>, ptr32<const void>);
#else
extern void fn_8007E74C(void (*)(void), void*);
#endif
extern void fn_80080330(f32, f32);
extern Color* fn_800CD204(int);
extern void fn_80080508(Color);
extern char* fn_80291314(const char*, int);
extern int fn_80290DDC(char*, const char*, ...);
extern void fn_80080C24(const char*);
extern void fn_8007E7B4(void);
extern void fn_80179A7C(void*, int);
extern void fn_80179888(void*, int);
extern void fn_80179A84(void*);
extern int fn_80291188(const char*, const char*);
extern char* fn_800C4058(const char*);
#if TARGET_PC
extern FE10_PROTO void fn_8007E41C(p32arg, p32arg, int, int);
#else
extern void fn_8007E41C(int, int, int, int);
#endif
extern int fn_800CA3DC(const char*, int, f32);
extern void fn_80080A94(f32);
#define LINE(m, n) ((m)->lines[((n) + 0x100) & 0xFF])

static inline int FindCol(YellFaces& t, const char* s) {
    if (s == 0) {
        return -1;
    }
    YellFace* e;
    for (e = t.e; e->key; e++) {
        if (fn_80291188(s, e->key) == 0) {
            return e - t.e;
        }
    }
    return -1;
}

void fn_8014FF44(Msg* m) {
    
    int i;
    char* s;
    int y;
    int k;
    int d;
    f32 w;
    
    m->alpha += m->dalpha;
    if (m->alpha > 0xFF) {
        m->alpha = 0xFF;
    }
    if (m->alpha < 0) {
        m->alpha = 0;
    }
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 17.0f, 1.0f);
    fn_8007E174(NULL, 0x10);
    fn_8007E7DC(m->alpha);
    fn_8007E164();
    fn_800800D4(1);
    fn_800803F0(16.0f, 43.0f, 592.0f, 434.0f);
    fn_800804D4(0, 0, 0, 0xE0);
    fn_80080308();
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 16.0f, 1.0f);
    fn_8007E174(NULL, 0x13);
    fn_8007E74C(fn_8014FC58, NULL);
    fn_8007E164();
    for (i = 0; i < 0x13; i++) {
        int n = m->line - i - m->scroll / 25;
        if (n < 0) {
            break;
        }
        s = LINE(m, n);
        y = m->scroll % 25 + (0x191 - i * 25);
        if (s[0] == '-') {
            if (s[1] == 'F') {
                YellFaces t = lbl_80369E70;
                char buf[0x1C];
                k = FindCol(t, s + 3);
                if (k >= 0) {
                    fn_8007E154();
                    fn_8007E41C(*(int*)(m->pad4220 + 8), k, 0, 0x10);
                    fn_8007E164();
                    fn_800800D4(1);
                    fn_80080388(48.0f, y + 0x16, 64.0f, 64.0f);
                    fn_80080308();
                    fn_8007E154();
                    fn_8007E174(NULL, 0x13);
                    fn_8007E164();
                }
                fn_80290DDC(buf, "%s", fn_80291314(s, '*') + 1);
                w = 0.4f * (f32)fn_800CA3DC(fn_800C4058(buf), -1, 1.0f);
                fn_800800D4(5);
                fn_80080330(80.0f - w, y + 0x56);
                fn_80080508(*fn_800CD204(0xD));
                fn_80080A94(0.8f);
                fn_80080C24(fn_800C4058(buf));
                fn_80080308();
            }
        } else {
            d = 0;
            if (*(u32*)(s + 1) == 0x23463031) {
                d = -4;
            }
            fn_800800D4(6);
            fn_80080508(lbl_80386D90[(s8)s[0] - 0x30]);
            fn_80080330(128.0f, y + d);
            fn_80080C24(s + 1);
            fn_80080308();
        }
    }
    fn_8007E154();
    fn_8007E7B4();
    fn_8007E164();
    if (m->obj != NULL) {
        fn_80179A7C(m->obj, (u8)m->alpha);
        fn_80179888(m->obj, m->h423A - m->scroll);
        fn_80179A84(m->obj);
    }
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E164();
}
}
