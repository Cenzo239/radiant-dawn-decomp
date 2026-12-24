#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

extern "C" void fn_800539F8(void) {
    Unit2* u = (Unit2*)lbl_803CA870.unit;
    fn_80103D50(u, -1);
    fn_800620A8(&lbl_803CAB38, u->x102, u->y103);
}

extern "C" void fn_80053A7C(void) {
    fn_80068A58();
}

extern "C" void fn_80053A80(void) {
    s8 y;
    s8 x;
    Unit* u = fn_800677E4();
    fn_800679EC();
    y = u->y103;
    x = u->x102;
    {
        s8 z = fn_8012408C(u);
        fn_8014083C(x, y, z);
    }
    fn_80122460(u);
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
void fn_800527F8(void);
void fn_80052834(void);
void fn_80052890(void);
void fn_80052A78(void);
void fn_80052B64(void* p);
void fn_80052FC8(void* p);
void fn_800531D8(void);
void fn_80053298(void* p);
void fn_800532F8(void* p);
void fn_80053490(void* p);
void fn_800534C8(void);
void fn_800534D8(void* p);
void fn_80053578(void* p);
void fn_800536BC(void* p);
void fn_80053704(void* p);
void fn_8005386C(void* p);
void fn_80067B78(void);
int fn_8009EEEC(void* p);
int fn_8009F1A8(void* p);
int fn_8009F958(void* p);
int fn_8009FB28(void* p);
int fn_8009FBF4(void* p);
int fn_800A1D40(void);
void fn_80113370(void);
void fn_801856F4(void);
void fn_80192FD4(void);
void fn_80280EA4(void);
}
#pragma push
#pragma pool_strings off /* the names are objects of their own, before the string pool of the functions */
#pragma readonly_strings on
/* E_BMapPlph, the script of the player phase on the battle map. The steps jump between the labels with fn_80083DC4.
 * Low half of a word: opcode; high half: its argument. 1001 label, 100A wait a frame, 100C goto, 200F call, 2012 call
 * and wait a frame if it returns 0, 2025 end the process of that name, 1206 wait for the camera (fn_80053CD4). */
void* lbl_8037DB60[109] = {
    (void*)0x2003, (void*)"E_BMapPlph",

    (void*)0x1001, /* 0 */
    (void*)0x100A,
    (void*)0x1206,
    (void*)0x200F, (void*)fn_80053A7C,
    (void*)0x200F, (void*)fn_801856C8,

    (void*)0x11001, /* 1: the player picks a unit */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80067B78,
    (void*)0x200F, (void*)fn_80052B64,
    (void*)0x200F, (void*)fn_80052890,
    (void*)0x200F, (void*)fn_800527F8,
    (void*)0x1100C,

    (void*)0x21001, /* 2: a unit was picked */
    (void*)0x2012, (void*)fn_8009FBF4,
    (void*)0x200F, (void*)fn_80053A80,

    (void*)0x31001, /* 3 */
    (void*)0x200F, (void*)fn_801856C8,
    (void*)0x200F, (void*)fn_80280EA4,

    (void*)0x41001, /* 4: the player picks the tile it goes to */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80052FC8,
    (void*)0x200F, (void*)fn_80052A78,
    (void*)0x200F, (void*)fn_80052834,
    (void*)0x4100C,

    (void*)0xA1001, /* 10: cancelled, back to the unit */
    (void*)0x200F, (void*)fn_800539F8,
    (void*)0x1206,
    (void*)0x100C,

    (void*)0x61001, /* 6: a tile was picked */
    (void*)0x200F, (void*)fn_801856F4,

    (void*)0x51001, /* 5: the unit moves */
    (void*)0x200F, (void*)fn_80053704,
    (void*)0x200F, (void*)fn_8005386C,

    (void*)0x71001, /* 7 */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800531D8,
    (void*)0x200F, (void*)fn_80192FD4,

    (void*)0x81001, /* 8: the unit's command menu, then the command */
    (void*)0x200F, (void*)fn_80053298,
    (void*)0x200F, (void*)fn_80193014,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800532F8,
    (void*)0x200F, (void*)fn_80053490,
    (void*)0x200F, (void*)fn_800534C8,
    (void*)0x200F, (void*)fn_80053578,
    (void*)0x2025, (void*)"E_TaikiToken",
    (void*)0x2012, (void*)fn_8009F958, /* map events of the kinds 4, 7, 2 and 1 */
    (void*)0x2012, (void*)fn_8009FB28,
    (void*)0x2012, (void*)fn_8009F1A8,
    (void*)0x2012, (void*)fn_8009EEEC,
    (void*)0x2012, (void*)fn_800A1D40,
    (void*)0x200F, (void*)fn_800534D8,
    (void*)0x100C,

    (void*)0x91001, /* 9: the map menu */
    (void*)0x200F, (void*)fn_800536BC,
    (void*)0x100C,

    (void*)0xB1001, /* 11 */
    (void*)0x100A,
    (void*)0x2025, (void*)"E_TaikiToken",
    (void*)0x2012, (void*)fn_8009F958,
    (void*)0x2012, (void*)fn_8009FB28,
    (void*)0x2012, (void*)fn_8009F1A8,
    (void*)0x2012, (void*)fn_8009EEEC,
    (void*)0x2012, (void*)fn_800A1D40,
    (void*)0x200F, (void*)fn_80113370,
    (void*)0x100C,
    0,
};
#pragma pop
#endif

extern "C" int fn_80053AEC(ScriptCtx* c) {
    u32 w = *c->pc;
    if ((w >> 24) == lbl_803CA870.b0c) {
        fn_80083DC4(c, (w >> 16) & 0xff);
    }
    c->pc++;
    return 1;
}

extern "C" int fn_80053B4C(ScriptCtx* c) {
    if (lbl_804CB728 == 9) {
        fn_80083DC4(c, (*c->pc >> 16) & 0xff);
    }
    c->pc++;
    return 1;
}

extern "C" int fn_80053BA0(ScriptCtx* c) {
    c->pc++;
    return 1;
}

extern "C" int fn_80053BB4(ScriptCtx* c) {
    c->pc++;
    return 1;
}

typedef void (*ScriptFn)(ScriptCtx*);
extern "C" int fn_80053BC8(ScriptCtx* c) {
    if (lbl_804CB728 == 9) {
        ScriptFn f = (ScriptFn)c->pc[1];
        c->pc += 2;
        f(c);
        c->pc -= 2;
    }
    c->pc += 2;
    return 1;
}

extern "C" int fn_80053C30(ScriptCtx* c) {
    fn_800310E4((const char*)c->pc[1], 0, 0x28, 0);
    c->pc += 2;
    return 1;
}

extern "C" int fn_80053C80(ScriptCtx* c) {
    fn_800310E4(fn_800D0864((const char*)c->pc[1]), 0, 0x28, 0);
    c->pc += 2;
    return 1;
}

extern "C" int fn_80053CD4(ScriptCtx* c) {
    if (fn_8012FCD8(0)) {
        return 0;
    }
    c->pc++;
    return 1;
}

extern "C" int fn_80053D24(ScriptCtx* c) {
    c->pc++;
    return 1;
}

extern "C" int fn_80053D38(ScriptCtx* c) {
    c->pc++;
    return 1;
}

extern "C" int fn_80053D4C(ScriptCtx* c) {
    c->pc++;
    return 1;
}

extern "C" int fn_80053D60(ScriptCtx* c) {
    fn_800CD4A4((s16)(*c->pc >> 16));
    c->pc++;
    return 1;
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8037DD18[48];
#else
/* Command table 2 of the process scripts (opcodes 0x200 to 0x20B). */
typedef int (*ScriptCmd)(ScriptCtx* c);
ScriptCmd lbl_8037DD18[12] = {
    fn_80053AEC, /* 200: goto, if the command chosen in the menu is the one in the argument */
    fn_80053B4C, /* 201: goto, if the menu was left with 9 */
    fn_80053BA0, /* 202: nothing */
    fn_80053BB4, /* 203: nothing */
    fn_80053BC8, /* 204: call, if the menu was left with 9 */
    fn_80053C30, /* 205: message text */
    fn_80053CD4, /* 206: wait for the camera */
    fn_80053D24, /* 207: nothing */
    fn_80053D38, /* 208: nothing */
    fn_80053D4C, /* 209: nothing */
    fn_80053C80, /* 20A: message id */
    fn_80053D60, /* 20B: fn_800CD4A4 with the argument */
};
#endif

extern "C" void fn_80053DAC(void) {
    fn_80089388(2, lbl_8037DD18);
}

extern "C" int fn_80053DBC(int a) {
    Unit2* u = fn_8002C590(&lbl_803C8E80);
    Unit2* o;
    s8 x;
    s8 y;
    if (u == 0) {
        return 0;
    }
    if (!(u->flags108 & 2)) {
        return 0;
    }
    o = u->link3f0;
    fn_8011EB4C(o, &x, &y);
    fn_801037D4(o->f8, o->f8->x102, o->f8->y103, x, y, a);
    fn_8011E300(o, x, y, 1);
    return 1;
}
