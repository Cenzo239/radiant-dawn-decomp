/* fn_8022DE0C (0x1CC): opens the on-screen string editor: starts its process, builds the window (0x80 bytes) and gives it
 * the text to edit. The file also has the process script and the vtable of the window. Exact; names and fields are
 * guesses. */
#include "game/rI_801DD7D4/types.h"
extern "C" {
u32 strlen(const char*);
void* fn_80081194(void*, void*);
void fn_801E4094(void*);
void fn_800453B4(void*, int);
void* fn_80079150(u32);
void fn_802167C8(void*, int, int, int, int, int, int);
void fn_801E5448(void*, void*);
void* fn_801E5640(void*, int, int);
void fn_8022B758(void*, const char*);
struct E { E() {} char c; };
void fn_800250B0(void*, int, u32, const char*, const char*, E);
extern u8 lbl_803CA870[];
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_803904D0[], lbl_80390540[];
#else
void fn_801E2424(void), fn_801E2924(void), fn_801E30C8(void), fn_801E31D4(void), fn_801E58A0(void), fn_80204A00(void);
void fn_80216A8C(void), fn_80216D74(void), fn_8021D108(void), fn_8021D110(void), fn_8021D344(void), fn_8021D34C(void);
void fn_8021D360(void);
void fn_8022C2D8(void), fn_8022C384(void), fn_8022C99C(void), fn_8022C9DC(void), fn_8022CAA4(void), fn_8022CB28(void);
void fn_8022CF6C(void), fn_8022D1CC(void), fn_8022D364(void), fn_8022D404(void), fn_8022D508(void), fn_8022D998(void);
void fn_8022D9E0(void), fn_8022DD70(void), fn_8022DDB4(void), fn_8022DFD8(void);
/* Process script of the editor. A command word holds the opcode in bits 0-11, the length in words in bits 12-15 and an
 * argument in the upper half (format: rJ_800799AC/NOTES.md). Used here:
 *   0x2003 name                      0x100A sleep
 *   0x2004 callback at the end       0x100C go to a label
 *   0x2005 callback of every frame   0x200F call
 *   0x1001 label                     0x201A call every frame until fn_80083B78 stops it
 *   0x1008 ends another process of this script, 0x1023 the parent goes on */
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
void* lbl_803904D0[27] = {
    (void*)0x2003, (void*)"BaseStringEditorProc",
    (void*)0x1008,
    (void*)0x2004, (void*)fn_8022DDB4,
    (void*)0x100A,
    (void*)0x2005, (void*)fn_801E58A0,
    (void*)0x1001,
    (void*)0x11001, /* the command column */
    (void*)0x200F, (void*)fn_8022D404,
    (void*)0x21001,
    (void*)0x201A, (void*)fn_8022D508,
    (void*)0x31001, /* the character grid */
    (void*)0x200F, (void*)fn_8022D998,
    (void*)0x41001,
    (void*)0x201A, (void*)fn_8022D9E0,
    (void*)0x1100C,
    (void*)0x51001, /* decided */
    (void*)0x1023,
    (void*)0x200F, (void*)fn_8022DD70,
    0,
};
#pragma pop
/* vtable of the editor window, a list of the four commands (its base class is fn_802167C8's) */
void* lbl_80390540[24] = {
    0, 0,
    (void*)fn_8022C2D8, /* 0x08 destructor */
    (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_8022CB28, /* 0x1C draw */
    (void*)fn_8022CF6C, /* 0x20 draw the cursor */
    (void*)fn_8022D1CC, /* 0x24 input */
    (void*)fn_8022D364, /* 0x28 input, passed on to the active part */
    (void*)fn_8022C384, /* 0x2C layout */
    (void*)fn_8021D360, (void*)fn_8021D108, (void*)fn_80204A00, (void*)fn_8021D110, (void*)fn_8021D34C, (void*)fn_8021D344,
    (void*)fn_8022C99C, /* 0x48 id of the help text */
    (void*)fn_8022C9DC, /* 0x4C position of the cursor */
    (void*)fn_80216A8C,
    (void*)fn_8022DFD8, /* 0x54 number of commands */
    (void*)fn_80216D74,
    (void*)fn_8022CAA4, /* 0x5C before drawing */
};
#endif
struct V { virtual void v08(); virtual void v0c(); virtual void* v10(int, int); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(int); };
struct W80 { void* vt; u8 p[4]; s16 x8; u8 p2[0x1e]; s16 x28; u8 p3[6]; f32 x30; u8 p4[0x3c]; int x70, x74, x78, x7c; };
struct Str { u32 w; u32 sz; u32 x; };
struct P1 { u8 p[0x40]; const char* x40; union { struct { u8 b0; }; u32 u; } x44; u32 x48; u32 x4c; };
P1* fn_8022DE0C(const char* a, const char* b, int c, void* d) {
    P1* o = (P1*)fn_80081194(lbl_803904D0, d);
    W80* w;
    if (o) {
        fn_801E4094(o);
        o->x40 = 0;
        o->x44.u = 0;
        o->x48 = 0;
        o->x4c = 0;
    }
    fn_800453B4(lbl_803CA870, 0);
    w = (W80*)fn_80079150(0x80);
    if (w) {
        fn_802167C8(w, 0x7a, 0x5e, 0x1ce, 0x11c, 0x1f4, 0);
        w->vt = lbl_80390540;
        w->x70 = 0;
        w->x74 = 0;
        w->x78 = 0;
        w->x7c = 0;
        ((V*)w)->v2c();
    }
    w->x8 = 0;
    w->x28 = 8;
    w->x30 = 0.0f;
    ((V*)w)->v38(0);
    fn_801E5448(o, w);
    ((W80*)((V*)fn_801E5640(o, 0, 0))->v10(0x80, 0))->x7c = c;
    {
    V* q = (V*)fn_801E5640(o, 0, 0);
    o->x40 = a;
    fn_8022B758(q->v10(0x80, 0), a);
    }
    {
    u32 sz;
    if ((o->x44.u >> 31) == 0) sz = o->x44.b0 & 0x7f; else sz = o->x48;

    fn_800250B0(&o->x44, 0, sz, b, b + strlen(b), E());
    }
    return o;
}
}
