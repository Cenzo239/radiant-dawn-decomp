#include "game/rI_801DD7D4/types.h"
extern "C" {
void* fn_80083B84(void*);
void* fn_801E5640(void*, int, int);
extern u8 lbl_8038FF24[];
struct E5 { u8 p[0x5c]; u8* x5c; };
struct It { u8 p[0x1f]; u8 x1f; };
struct Sl { It* x0; u8 x4; u8 x5; };
int fn_80228E5C(void) {
        u8* b;
    Sl* s;
    int off;
    It* q;
    int f;
    int i;
    b = ((E5*)fn_801E5640(fn_80083B84(lbl_8038FF24), 0x82, 0))->x5c;
    f = 0;
    i = 0;
    off = 0;
    for (; i < 18; i++) {
        s = (Sl*)(b + 0x12c + off);
        if (s && (q = s->x0) != 0 && q->x1f && !(s->x5 & 1)) {
            f = 1;
            break;
        }
        off += 8;
    }
    int r = 2;
    if (f) r = 0;
    return r;
}
int fn_8011AB30(void*);
int fn_80127A90(void*);
int fn_8011B8A4(void*);
It* fn_8010B22C(int);
int fn_80119F24(It*, void*);
extern int lbl_804CB7A8;
struct X4 { u8 p[4]; s8 x4; };
int fn_8022906C(X4* o) {
    int found;
    u8* u;
    int i;
    o->x4 = 0;
    u = ((E5*)fn_801E5640(fn_80083B84(lbl_8038FF24), 0x82, 0))->x5c;
    if ((u8)fn_8011AB30(u + 0x12c) >= 6) {
        o->x4 = -1;
        return 2;
    }
    {
        found = fn_80127A90(u);
        int d = found - fn_8011B8A4(u + 0x12c);
        if (d < 0) d = 0;
        if (d <= 0) {
            o->x4 = -2;
            return 2;
        }
    }
    found = 0;
    for (i = 0; i < lbl_804CB7A8; i++) {
        It* t = fn_8010B22C(i);
        if (t->x1f && fn_80119F24(t, u)) {
            found = 1;
            break;
        }
    }
    if (!found) {
        o->x4 = -3;
        return 2;
    }
    return 0;
}
struct WV { virtual void v08(); virtual const char* v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); };
int fn_800CA3DC(const char*, int, f32);
int fn_800CA7A4(const char*, int, f32);
void fn_801E6DA0(s16, s16, int, const char*, ...);
struct TF { u8 p[0x30]; s16 x30, x32; u8 p2[5]; u8 x39; };
void fn_801FD28C(WV* o, void* a, TF* t) {
    f32 x, y;
    int c;
    o->v50();
    x = t->x30;
    y = t->x32;
    x -= (f32)(fn_800CA3DC(o->v0c(), -1, 1.0f) >> 1);
    y += (f32)((0x20 - fn_800CA7A4(o->v0c(), -1, 1.0f)) >> 1);
    c = 0x1f;
    if (t->x39 == 2) c = 0;
    fn_801E6DA0(x, y, c, o->v0c());
}
void* fn_80081194(void*, void*);
void* fn_80081050(void*, void*);
void fn_801E4094(void*);
u8 fn_801E7164(void);
/* The .data of this translation unit (0x8038E1D0..0x8038E6C0; the jump tables of fn_80204EB4 and fn_80205258
   follow it). fn_80204348 addresses its tables from the start of the section, so they have to be defined here and
   not declared, and with them everything up to the jump tables. The other functions name what they use of it by its
   label. This block has to stay after the functions of other link units in this file: the TU generator copies
   whatever precedes a function into that function's unit. */
#if TARGET_PC
extern u8 lbl_8038E1D0[]; /* the port takes the data objects from the dtk split */
#define sMuston (lbl_8038E1D0 + 0x13c)
#define sLarabel (lbl_8038E1D0 + 0x180)
#define sJorge (lbl_8038E1D0 + 0x1c4)
#define sDaniel (lbl_8038E1D0 + 0x208)
#define sDayne (lbl_8038E1D0 + 0x24c)
#define sCrimea (lbl_8038E1D0 + 0x290)
#else
void fn_8002460C(void), fn_80058718(void), fn_801D5884(void), fn_801D588C(void), fn_801E2424(void), fn_801E2924(void);
void fn_801E30C8(void), fn_801E31D4(void), fn_801EBE0C(void), fn_801EBE14(void), fn_801ECE40(void), fn_801ECF94(void);
void fn_801ED010(void), fn_801ED0E8(void), fn_801ED13C(void), fn_801ED20C(void), fn_801ED238(void), fn_801ED290(void);
void fn_801ED8FC(void), fn_801EDC18(void), fn_801EDE3C(void);
void fn_802020AC(void), fn_80202344(void), fn_8020291C(void), fn_80202FF4(void), fn_80203838(void), fn_802038BC(void);
void fn_80203DD4(void), fn_80203DD8(void), fn_80203EC4(void), fn_80203F80(void), fn_80204064(void), fn_8020411C(void);
void fn_80204174(void), fn_802041FC(void), fn_80204280(void), fn_80204284(void), fn_80204334(void), fn_80204344(void);
void fn_8020446C(void), fn_80204904(void), fn_80204944(void), fn_80204960(void), fn_80204EB4(void), fn_80205258(void);
void fn_802053FC(void), fn_8020540C(void), fn_80205584(void);
extern const char lbl_8036F3D0[]; /* "BaseSecondhandShopProc" */
extern const char lbl_8036FBB0[]; /* "AmulMetamorDesc" */
/* message names: MESS_SSHOP_<shopkeeper>_WELCOME, ASK_WHICH, ASK_OTHER_YES, ASK_OTHER_NO, ASK_CONFIRM, REJECT_VALUABLE,
   REJECT_VALUABLE_NEXT, VIEW_POINT, THANKS, EXIT, and MESS_SSHOP_HELP00..HELP05 for all of them */
extern const char lbl_8036F3E8[], lbl_8036F404[], lbl_8036F420[], lbl_8036F440[], lbl_8036F460[], lbl_8036F480[], lbl_8036F4A4[], lbl_8036F4CC[], lbl_8036F4EC[], lbl_8036F508[];
extern const char lbl_8036F598[], lbl_8036F5B4[], lbl_8036F5D4[], lbl_8036F5F8[], lbl_8036F618[], lbl_8036F638[], lbl_8036F660[], lbl_8036F688[], lbl_8036F6A8[], lbl_8036F6C8[];
extern const char lbl_8036F6E0[], lbl_8036F6FC[], lbl_8036F718[], lbl_8036F738[], lbl_8036F758[], lbl_8036F778[], lbl_8036F79C[], lbl_8036F7C4[], lbl_8036F7E0[], lbl_8036F7F8[];
extern const char lbl_8036F810[], lbl_8036F82C[], lbl_8036F848[], lbl_8036F868[], lbl_8036F888[], lbl_8036F8A8[], lbl_8036F8CC[], lbl_8036F8F4[], lbl_8036F914[], lbl_8036F930[];
extern const char lbl_8036F948[], lbl_8036F964[], lbl_8036F980[], lbl_8036F9A0[], lbl_8036F9C0[], lbl_8036F9E0[], lbl_8036FA04[], lbl_8036FA2C[], lbl_8036FA48[], lbl_8036FA60[];
extern const char lbl_8036FA78[], lbl_8036FA94[], lbl_8036FAB0[], lbl_8036FAD0[], lbl_8036FAF0[], lbl_8036FB10[], lbl_8036FB34[], lbl_8036FB5C[], lbl_8036FB7C[], lbl_8036FB98[];
extern const char lbl_8036F520[], lbl_8036F534[], lbl_8036F548[], lbl_8036F55C[], lbl_8036F570[], lbl_8036F584[];
/* process script of the scene: an opcode in the low half of each command, some followed by an operand */
void* lbl_8038E1D0[79] = {
    (void*)0x2003, (void*)lbl_8036F3D0, (void*)0x54911001, (void*)0x2004, (void*)fn_802041FC, (void*)0x100A,
    (void*)0x1110, (void*)0x2005, (void*)fn_80204280,
    (void*)0x22010, (void*)fn_80058718, (void*)0x22010, (void*)fn_8002460C,
    (void*)0x11001, (void*)0x22103, (void*)0x12C, (void*)0x100C,
    (void*)0x21001, (void*)0x72102, (void*)0x12C, (void*)0x100C,
    (void*)0x1001, (void*)0x200F, (void*)fn_802020AC,
    (void*)0x31001, (void*)0x200F, (void*)fn_80202344, (void*)0x1104,
    (void*)0x41001, (void*)0x200F, (void*)fn_8020291C,
    (void*)0x51001, (void*)0x201A, (void*)fn_80202FF4, (void*)0x200F, (void*)fn_80203838, (void*)0x200F, (void*)fn_802038BC,
    (void*)0x61001, (void*)0x200F, (void*)fn_80203DD4, (void*)0x5100C,
    (void*)0x71001, (void*)0x200F, (void*)fn_80203DD8,
    (void*)0x81001, (void*)0x200F, (void*)fn_80203EC4,
    (void*)0x91001, (void*)0x201A, (void*)fn_80203F80, (void*)0x54911001,
    (void*)0xA1001, (void*)0x201A, (void*)fn_80204064, (void*)0x4100C,
    (void*)0xB1001, (void*)0x200F, (void*)fn_8020411C, (void*)0x201A, (void*)fn_80204174,
    (void*)0xC2010, (void*)fn_80058718, (void*)0xC2010, (void*)fn_8002460C, (void*)0x32102, (void*)0x12C, (void*)0x1104,
    (void*)0xC1001, (void*)0xD2011, (void*)fn_80058718, (void*)0xD2011, (void*)fn_8002460C, (void*)0x72103, (void*)0x12C,
    (void*)0x1023, (void*)0x100A, (void*)0xD1001, 0,
};
/* the shopkeepers' messages, picked by fn_801E7164 (1..6) */
static const char* sMuston[17] = {
    lbl_8036F3E8, lbl_8036F404, lbl_8036F420, lbl_8036F440, lbl_8036F460, lbl_8036F480, lbl_8036F4A4, lbl_8036F4CC, lbl_8036F4EC, lbl_8036F508,
    lbl_8036F520, lbl_8036F534, lbl_8036F548, lbl_8036F55C, lbl_8036F570, lbl_8036F584, 0,
};
static const char* sLarabel[17] = {
    lbl_8036F598, lbl_8036F5B4, lbl_8036F5D4, lbl_8036F5F8, lbl_8036F618, lbl_8036F638, lbl_8036F660, lbl_8036F688, lbl_8036F6A8, lbl_8036F6C8,
    lbl_8036F520, lbl_8036F534, lbl_8036F548, lbl_8036F55C, lbl_8036F570, lbl_8036F584, 0,
};
static const char* sJorge[17] = {
    lbl_8036F6E0, lbl_8036F6FC, lbl_8036F718, lbl_8036F738, lbl_8036F758, lbl_8036F778, lbl_8036F79C, lbl_8036F7C4, lbl_8036F7E0, lbl_8036F7F8,
    lbl_8036F520, lbl_8036F534, lbl_8036F548, lbl_8036F55C, lbl_8036F570, lbl_8036F584, 0,
};
static const char* sDaniel[17] = {
    lbl_8036F810, lbl_8036F82C, lbl_8036F848, lbl_8036F868, lbl_8036F888, lbl_8036F8A8, lbl_8036F8CC, lbl_8036F8F4, lbl_8036F914, lbl_8036F930,
    lbl_8036F520, lbl_8036F534, lbl_8036F548, lbl_8036F55C, lbl_8036F570, lbl_8036F584, 0,
};
static const char* sDayne[17] = {
    lbl_8036F948, lbl_8036F964, lbl_8036F980, lbl_8036F9A0, lbl_8036F9C0, lbl_8036F9E0, lbl_8036FA04, lbl_8036FA2C, lbl_8036FA48, lbl_8036FA60,
    lbl_8036F520, lbl_8036F534, lbl_8036F548, lbl_8036F55C, lbl_8036F570, lbl_8036F584, 0,
};
static const char* sCrimea[17] = {
    lbl_8036FA78, lbl_8036FA94, lbl_8036FAB0, lbl_8036FAD0, lbl_8036FAF0, lbl_8036FB10, lbl_8036FB34, lbl_8036FB5C, lbl_8036FB7C, lbl_8036FB98,
    lbl_8036F520, lbl_8036F534, lbl_8036F548, lbl_8036F55C, lbl_8036F570, lbl_8036F584, 0,
};
/* pointers to member functions fn_80202344 uses: fn_8020446C, which empties a list, and the virtual function at +0x60 */
void* lbl_8038E4A4[3] = { 0, (void*)-1, (void*)fn_8020446C };
void* lbl_8038E4B0[3] = { 0, (void*)0x60, 0 };
/* the process script fn_802038BC starts */
void* lbl_8038E4C0[10] = {
    (void*)0x2003, (void*)lbl_8036FBB0, (void*)0x200F, (void*)fn_80204284, (void*)0x200F, (void*)fn_80204334,
    (void*)0x200F, (void*)fn_80204344, (void*)0xB1001, 0,
};
/* virtual tables of the widgets fn_80202344 builds: the tab header, its base class and the base class of the list */
void* lbl_8038E4E8[12] = {
    0, 0, (void*)fn_80204960, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_80204EB4, (void*)fn_802053FC, (void*)fn_8020540C, (void*)fn_80205584, (void*)fn_80204944,
};
void* lbl_8038E518[12] = {
    0, 0, (void*)fn_80204904, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_80205258, (void*)fn_802053FC, (void*)fn_8020540C, (void*)fn_80205584, (void*)fn_80204944,
};
/* The list's table is the first 26 words. No code uses the rest. It looks like the data of inline functions whose code
   the original link took from another object: a second copy of fn_801ECE40's jump table, three pointers to virtual
   functions, a script and tables whose references to dropped code are zero. The data itself stayed because
   fn_80204348 refers to the section as a whole. */
#define CASE(off) (void*)((char*)fn_801ECE40 + (off))
void* lbl_8038E548[94] = {
    0, 0, 0, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801ED290, (void*)fn_801ED8FC, (void*)fn_801EDC18, (void*)fn_801EDE3C, 0, 0, 0, 0,
    (void*)fn_801EBE14, (void*)fn_801EBE0C, (void*)fn_801ECE40, (void*)fn_801ECF94, (void*)fn_801ED010,
    (void*)fn_801ED0E8, (void*)fn_801ED13C, (void*)fn_801ED20C, (void*)fn_801ED238, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    CASE(0x38), CASE(0x40), CASE(0x48), CASE(0x50), CASE(0x58), CASE(0x78), CASE(0x60), CASE(0x60), CASE(0x60),
    CASE(0x60), CASE(0x60), CASE(0x68), CASE(0x78), CASE(0x50), CASE(0x70), CASE(0x70), CASE(0x70),
    0, (void*)0x1C, 0, 0, (void*)0x20, 0, 0, (void*)0x28, 0,
    (void*)0x2003, 0, (void*)0x2004, 0, (void*)0x100A, (void*)0x200F, 0, (void*)0x201A, 0, (void*)0x200F, 0, (void*)0x201A, 0, 0,
};
#undef CASE
#endif
struct O4 { u8 p[0x40]; int x40; u8 x44; int x48; int x4c; };
O4* fn_80204348(void* p) {
    O4* o;
    if (p) o = (O4*)fn_80081194(lbl_8038E1D0, p); else o = (O4*)fn_80081050(lbl_8038E1D0, p);
    if (o) {
        fn_801E4094(o);
        o->x40 = 0;
        o->x44 = 0;
        o->x48 = 0;
        o->x4c = 0;
    }
    o->x44 = fn_801E7164();
    switch (o->x44) {
    case 1: o->x48 = (int)sMuston; break;
    case 2: o->x48 = (int)sLarabel; break;
    case 3: o->x48 = (int)sJorge; break;
    case 4: o->x48 = (int)sDaniel; break;
    case 5: o->x48 = (int)sDayne; break;
    case 6: o->x48 = (int)sCrimea; break;
    }
    return o;
}
}
