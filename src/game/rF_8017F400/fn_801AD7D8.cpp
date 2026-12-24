/* The timed texts of the events: the scripts of the two processes, and the text on a bar. */
#include "game/rF_8017F400/u_801AD514.h"
#pragma auto_inline off
#pragma readonly_strings on /* the name of the processes is .sdata2 (lbl_804CF0D0) */
extern "C" {
struct C4 { u8 r, g, b, a; };
struct TexH { u16 x0, x2; };
extern void* lbl_804CB58C;
extern void* fn_80006A0C(void*, int);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
#if TARGET_PC
extern FE10_PROTO void fn_8007E174(p32arg, int);
#else
extern void fn_8007E174(int, int);
#endif
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E7DC(int);
extern void fn_800800D4(int);
extern void fn_80080388(f32, f32, f32, f32);
extern void fn_800804D4(int, int, int, int);
extern void fn_80080308(void);
extern void fn_80080578(int);
struct W { u32 v; };
extern void fn_80080940(C4, W, C4, W);
extern void fn_801BCA5C(f32);
extern const char* fn_800D0864(const char*);
extern int fn_800CA3DC(const char*, int, f32);
extern void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);

/* The processes (format: rJ_800799AC/NOTES.md): 0x2003 name, 0x201A call every frame until fn_80083B78, 0x2005 call every
   frame after the script, 0 end. The original file defines them here, between fn_801AD614 and fn_801AD7D8: their name
   comes before the two colours in .sdata2. */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
void* lbl_80389210[] = { /* a text alone */
    (void*)0x2003, (void*)"E_Timei",
    (void*)0x201A, (void*)fn_801AD5A4, /* one frame */
    (void*)0x2005, (void*)fn_801AD514, /* draws it */
    (void*)0x201A, (void*)fn_801AD614, /* until it has faded out, or a key */
    0,
};
void* lbl_80389234[] = { /* a text on a bar */
    (void*)0x2003, (void*)"E_Timei",
    (void*)0x201A, (void*)fn_801AD5A4,
    (void*)0x2005, (void*)fn_801AD7D8,
    (void*)0x201A, (void*)fn_801AD614,
    0,
};
#endif

/* the two colours of the bar's end, which fades away to the right */
static const C4 kA = {0, 0, 0, 160};
static const C4 kB = {0, 0, 0, 160};

void fn_801AD7D8(TimedText* p) {
    void* arch = lbl_804CB58C;
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 9.0f, 1.0f);
    fn_8007E7DC(p->alpha);
    fn_8007E164();
    {
    TexH* q = *(TexH**)fn_80006A0C(arch, 2);
    u16 w;
    u16 h;
    h = q->x0 - 4;
    w = q->x2;
    fn_8007E154();
    fn_8007E174(0, 0x10);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080388(p->x, p->y, w, h);
    fn_800804D4(0, 0, 0, 0xA0);
    fn_80080308();
    fn_800800D4(3);
    fn_80080388(p->x + w, p->y, 32.0f, h);
    fn_80080578(0);
    }
    {
    W w;
    w.v = 0;
    fn_80080940(kA, w, kB, w);
    }
    fn_80080308();
    fn_801BCA5C(-0.1f);
    {
    int wd = fn_800CA3DC(fn_800D0864(p->text), -1, 1.0f);
    f32 fw = wd;
    int x = (int)((f32)(p->x + 0x4E) - 0.5f * fw);
    s16 y = p->y;
    fn_8007E154();
    fn_8007E174(0, 0x13);
    fn_8007E164();
    fn_800CB3A8(1.0f, 0.0f, x, y, 0xD, 0, 0, fn_800D0864(p->text));
    }
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E164();
}
}
