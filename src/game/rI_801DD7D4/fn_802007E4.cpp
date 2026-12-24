/* fn_802007E4: draw of the shop info box: owned count ("---" when no item) and funds, each with its unit.
 * Levers: the right edges left as repeated expressions, fn_800CA3DC returning s16, and the declaration order
 * (w1 last, y2 after s2). */
#include "game/rI_801DD7D4/shopinfo_str.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef float f32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0
#define NULL 0
extern "C" {
extern u32 lbl_804CB700;
extern char lbl_803E7290[];
extern char lbl_803C8E80[];
struct C4 { u8 r, g, b, a; };
int fn_800CB0FC(int, f32);
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E174(int, int);
void fn_8007E720(f32);
void fn_8007E74C(void*, void*);
void fn_8007E7B4(void);
void fn_800800D4(int);
void fn_80080308(void);
void fn_80080330(f32, f32);
void fn_80080ABC(int, f32);
void fn_80080C24(const char*);
void fn_80176EA8(int, int, int, const char*);
void fn_801D8ADC(int, int, int, int);
const char* fn_800D0864(const char*);
void fn_800CB3A8(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);
void fn_800CB278(int, int, int, const char*, ...);
C4* fn_800CD204(int i);
void fn_80080508(C4);
void fn_80176F7C(int, int, int, int, int);
u32* fn_801E2204(void*, void*, void*);
void fn_801E2104(void* p, void* arg);
}
struct DB { u8 pad[0x44]; };
class DV : public DB {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14();
    virtual int v18(int, int, int);
    virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48();
    virtual int v4C(); virtual int v50();
};
#define FONT ((DV*)lbl_803E7290)
class WV { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual int v30(); virtual int v34(); };
static inline void ALPHA(f32 f) { fn_8007E154(); fn_8007E720(f); fn_8007E164(); }
extern "C" {

extern u8 lbl_803CAB38[];
s16 fn_800CA3DC(const char*, f32, int);
void fn_801E6DA0(int, int, int, const char*, ...);
int fn_801E7490(void*);
int fn_800626E0(void*);
void fn_80080B00(int, void*, f32);
}
class WU { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); u32 x4; u8 p8[0x16]; s16 x1e, x20; u8 p22[0x16]; u32 x38; u8 p3c[0x4]; void* x40; };
static inline int wd(const char* s) { return fn_800CA3DC(s, 1.0f, -1); }

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* Virtual tables of the six information boxes (.data 0x8038E070..0x8038E1D0). The constructors are inline functions, so
   the users are the screens that show a box. A table is two zero words (no RTTI) and the functions: +0x08 destructor,
   +0x1C draw (the frame, then the text), +0x24 input, +0x2C inner rectangle, and at the end the frame and the text; the
   others are the same as in most widgets. */
extern "C" {
typedef void (*VFunc)(void);
void fn_801D5884(void), fn_801D588C(void), fn_801E2424(void), fn_801E2924(void), fn_801E2DF4(void), fn_801E2DF8(void);
void fn_801E2DFC(void);
void fn_802007A8(void), fn_802007E4(WU*), fn_80200A80(void), fn_80200ADC(void), fn_80200B18(void), fn_80200DAC(void);
void fn_80200E08(void), fn_80200E40(void), fn_80200E50(void), fn_80201040(void), fn_8020109C(void), fn_802010D4(void);
void fn_80201100(void), fn_80201110(void), fn_8020132C(void), fn_80201388(void), fn_80201508(void), fn_80201650(void);
void fn_80201670(void), fn_802016AC(void), fn_80201ACC(void), fn_80201B28(void), fn_80201B64(void), fn_80201C84(void);
void fn_80201CE0(void), fn_80201D18(void), fn_80201D58(void), fn_80201D90(void), fn_80201DD0(void), fn_80201E94(void);
void fn_80201F38(void), fn_80201F7C(void), fn_80201FBC(void), fn_80201FF4(void), fn_80202034(void), fn_8020206C(void);
/* the names of the shop and of its keeper: every shop screen (fn_802020AC, fn_80205E50, fn_8020B408, fn_8022DFE0) */
VFunc lbl_8038E070[14] = {
    0, 0, fn_80201D18, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_80201C84, fn_801E2DF4, fn_801E2DF8,
    fn_801E2DFC, fn_80201CE0, fn_80201B28, fn_80201B64,
};
/* the owner of an item, how many there are of it, and the funds: second-hand shop (fn_8020291C) */
VFunc lbl_8038E0A8[14] = {
    0, 0, fn_80201D90, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_80201ACC, fn_801E2DF4, fn_801E2DF8,
    fn_801E2DFC, fn_80201D58, fn_80201670, fn_802016AC,
};
/* an item and how many to buy, with an arrow at each end: weapon and item shop (fn_80207670, fn_80208388, fn_8020CC28,
   fn_8020D940) */
VFunc lbl_8038E0E0[16] = {
    0, 0, fn_80201E94, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_8020132C, fn_80201388, fn_80201508,
    fn_80201650, fn_80201DD0, fn_8020109C, fn_802010D4, fn_80201100, fn_80201110,
};
/* an item and its uses: forge (fn_802328F8) */
VFunc lbl_8038E120[15] = {
    0, 0, fn_80201F7C, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_80201040, fn_801E2DF4, fn_801E2DF8,
    fn_801E2DFC, fn_80201F38, fn_80200E08, fn_80200E40, fn_80200E50,
};
/* a cost and the funds: forge (fn_8022E2D0 and others) */
VFunc lbl_8038E160[14] = {
    0, 0, fn_80201FF4, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_80200DAC, fn_801E2DF4, fn_801E2DF8,
    fn_801E2DFC, fn_80201FBC, fn_80200ADC, fn_80200B18,
};
/* how many there are of an item, and the funds: weapon and item shop (fn_80206310, fn_8020B8C8) */
VFunc lbl_8038E198[14] = {
    0, 0, fn_8020206C, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_80200A80, fn_801E2DF4, fn_801E2DF8,
    fn_801E2DFC, fn_80202034, fn_802007A8, (VFunc)fn_802007E4,
};
}
#endif

extern "C" void fn_802007E4(WU* o) {
    int x;
    int y;
    const char* d;
    const char* s2;
    int y2;
    int w2;
    const char* s0;
    int w1;
    o->v18();
    {
    int a = 0x1c - fn_800CB0FC(-1, 1.0f);
    a = (a + 0xc) >> 1;
    x = o->x1e + 0x16;
    y = a + o->x20;
    }
    fn_8007E154();
    fn_8007E720(-1.0f);
    fn_8007E174(0, (u16)(o->x38 | 3));
    fn_8007E164();
    s0 = fn_800D0864("MESS_SHOPINFO_NUM");
    w1 = fn_800CA3DC(s0, 1.0f, -1);

    fn_800CB278((s16)x, (s16)y, 0x1e, fn_800D0864("MESS_SHOPINFO_HAVE"));
    fn_800CB278((s16)((s16)x + 0xb8 - w1), (s16)y, 0x1e, s0);
    if (o->x40) {
        fn_800800D4(5);
        fn_80080508(*fn_800CD204(0x1f));
        fn_80080B00(1, fn_800CD204(0x2a), 1.0f);
        {
        int v = fn_801E7490(o->x40);
        fn_80176F7C((s16)x + 0xb0 - w1, (s16)y, 0, 0, v);
        }
        fn_80080308();
    } else {
        int dw;
        d = SHOPINFO_NONE;
        dw = fn_800CA3DC(d, 1.0f, -1);
        fn_801E6DA0((s16)(((s16)x + 0xb0 - w1) - dw), (s16)y, 0x1f, d);
    }
    y2 = y + 0x1c;

    s2 = fn_800D0864("MESS_SHOPINFO_GOLD");
    w2 = fn_800CA3DC(s2, 1.0f, -1);
    fn_800CB278((s16)x, (s16)y2, 0x1e, fn_800D0864("MESS_SHOPINFO_MONEY"));
    fn_800CB278((s16)((s16)x + 0xb8 - w2), (s16)y2, 0x1e, s2);
    fn_800800D4(5);
    fn_80080508(*fn_800CD204(0x1f));
    fn_80080B00(1, fn_800CD204(0x2a), 1.0f);
    fn_80176F7C((s16)x + 0xb0 - w2, (s16)y2, 0, 0, fn_800626E0(lbl_803CAB38));
    fn_80080308();
}
