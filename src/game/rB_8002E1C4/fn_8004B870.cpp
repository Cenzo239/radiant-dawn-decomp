/* fn_8004B870: static initialiser (__sinit) of the unit 0x8004A70C..0x8004BE18. Exact
   (check with --symbol-map fn_8004B870.symbols.json: "...bss.0" = lbl_803CAA20).
   Hand-written stand-in for global C++ objects with virtual classes: about 60 menu commands (one vtable
   pointer each, in .sbss), 19 menus {command list, vtable}, one item slot with a destructor and one item
   reference. The real class version compiles to the same code under the name __sinit.

   What made it exact: the compiler cuts a straight-line block about every 100 instructions *before* it
   removes dead stores, so the number of base-class levels decides where the scheduler and the register
   allocator start again. For 4-byte command objects the dead vtable stores cost nothing, for the two
   8-byte ones (lbl_804CB2F8, lbl_804CB350: a byte of state at +4) and for the menus every level counts.
   The levels below follow the inherited slots of the vtables in .data. A base constructor stores its
   vtable first and its members after it.

   The command lists, the scripts and the menus are defined here, at their original place: the original
   reaches them from two pooled base registers, so they belong to this translation unit.
   lbl_8037CFE8 (0x64) is a vtable of its own behind lbl_8037CF90 (0x58); only this function addresses it.
   The vt* names stand for vtables of intermediate classes that no code in the DOL references.
   Port: use real global objects. */
#include "game/rB_8002E1C4/types.h"

extern "C" {

struct CmdObj { void* vt; };                              /* menu command without data */
struct CmdObj8 { void* vt; u8 m; };                       /* menu command with one byte of state */
struct MenuObj { void* list; void* vt; u16 a, b; };       /* menu: zero-terminated command list */
struct MenuObj8 { void* list; void* vt; };
struct SItem { u8 b[0x28]; };                             /* item slot (fn_80111B34 / fn_80111C24) */
struct SChain { void* next; void* dtor; void* obj; };
struct ItemRef { u8* p; u8 kind; bool flag; };

extern CmdObj lbl_804CB2D8, lbl_804CB2DC, lbl_804CB2E0, lbl_804CB2E4, lbl_804CB2E8, lbl_804CB2EC;
extern CmdObj lbl_804CB2F0, lbl_804CB300, lbl_804CB304, lbl_804CB308, lbl_804CB30C, lbl_804CB310;
extern CmdObj lbl_804CB314, lbl_804CB318, lbl_804CB31C, lbl_804CB320, lbl_804CB324, lbl_804CB328;
extern CmdObj lbl_804CB32C, lbl_804CB330, lbl_804CB334, lbl_804CB338, lbl_804CB33C, lbl_804CB340;
extern CmdObj lbl_804CB344, lbl_804CB348, lbl_804CB358, lbl_804CB35C, lbl_804CB360, lbl_804CB364;
extern CmdObj lbl_804CB368, lbl_804CB36C, lbl_804CB370, lbl_804CB374, lbl_804CB378, lbl_804CB37C;
extern CmdObj lbl_804CB380, lbl_804CB384, lbl_804CB388, lbl_804CB38C, lbl_804CB390, lbl_804CB394;
extern CmdObj lbl_804CB398, lbl_804CB39C, lbl_804CB3A0, lbl_804CB3A4, lbl_804CB3A8, lbl_804CB3AC;
extern CmdObj lbl_804CB3B8, lbl_804CB3BC, lbl_804CB3C0, lbl_804CB3C4, lbl_804CB3C8, lbl_804CB3CC;
extern CmdObj lbl_804CB3D0, lbl_804CB3D4, lbl_804CB3DC, lbl_804CB3F0;
extern CmdObj8 lbl_804CB2F8, lbl_804CB350;
extern MenuObj8 lbl_804CB3B0;
extern ItemRef lbl_804CB3E8;
extern u8 lbl_804CA0C8[8];
extern u8 lbl_80361B28[];

/* vtables */
extern u8 lbl_8037B4CC[], lbl_8037B560[], lbl_8037B5FC[], lbl_8037B690[], lbl_8037B72C[];
extern u8 lbl_8037B7C0[], lbl_8037B854[], lbl_8037B8F0[], lbl_8037B984[], lbl_8037BA18[];
extern u8 lbl_8037BAB4[], lbl_8037BB50[], lbl_8037BBEC[], lbl_8037BC80[], lbl_8037BDA8[];
extern u8 lbl_8037BE08[], lbl_8037BE60[], lbl_8037BEB8[], lbl_8037BF10[], lbl_8037BF68[];
extern u8 lbl_8037BFC0[], lbl_8037C018[], lbl_8037C070[], lbl_8037C0C8[], lbl_8037C120[];
extern u8 lbl_8037C178[], lbl_8037C1D0[], lbl_8037C228[], lbl_8037C280[], lbl_8037C2D8[];
extern u8 lbl_8037C330[], lbl_8037C388[], lbl_8037C3E0[], lbl_8037C438[], lbl_8037C490[];
extern u8 lbl_8037C4E8[], lbl_8037C540[], lbl_8037C598[], lbl_8037C5F0[], lbl_8037C648[];
extern u8 lbl_8037C6A0[], lbl_8037C6F8[], lbl_8037C750[], lbl_8037C7A8[], lbl_8037C800[];
extern u8 lbl_8037C858[], lbl_8037C8B0[], lbl_8037C908[], lbl_8037C960[], lbl_8037C9B8[];
extern u8 lbl_8037CA10[], lbl_8037CA68[], lbl_8037CAC0[], lbl_8037CB18[], lbl_8037CB70[];
extern u8 lbl_8037CBC8[], lbl_8037CC20[], lbl_8037CC78[], lbl_8037CCD0[], lbl_8037CD28[];
extern u8 lbl_8037CD80[], lbl_8037CDD8[], lbl_8037CE30[], lbl_8037CE88[], lbl_8037CEE0[];
extern u8 lbl_8037CF38[], lbl_8037CF90[], lbl_8037CFE8[], lbl_8037D04C[], lbl_8037D0B0[];
extern u8 lbl_8037D108[], lbl_8037D160[], lbl_8037D1B8[], lbl_8037D210[];
extern u8 lbl_80383F28[], lbl_803804E4[], lbl_80380238[], lbl_80380050[], lbl_8037BD14[];
/* vtables of intermediate classes: every store of these dies, so they emit no reference */
extern u8 vtCmd0[], vtCmd[], vtCmdX[], vtCmdY[], vtCmdZ[], vtCmdW[], vtMenuP[], vtMenuU[];

void fn_80111B34(void*);
void fn_80111C24(void*, int);
void __register_global_object(void* o, void (*dtor)(void*, int), void* chain);
void fn_8004A9F0();
void fn_8004AA9C();
void fn_8004AB40();
void fn_8004AB54();
void fn_8004AB98();
void fn_8004AC78();
void fn_8004AC84();
void fn_8004ACD8();
void fn_8004AEF0();
void fn_8004AF00();
void fn_8004AF14();
void fn_8004AFB8();

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void *lbl_8037B268[], *lbl_8037B2FC[], *lbl_8037B348[], *lbl_8037B428[], *lbl_8037B490[];
extern MenuObj lbl_803CAA20, lbl_803CAA2C, lbl_803CAA38, lbl_803CAA44, lbl_803CAA50, lbl_803CAA5C, lbl_803CAA68;
extern MenuObj lbl_803CAA74, lbl_803CAA80, lbl_803CAA8C, lbl_803CAA98, lbl_803CAAA4, lbl_803CAAB0, lbl_803CAABC;
extern MenuObj lbl_803CAAC8, lbl_803CAB08, lbl_803CAB14, lbl_803CAB20, lbl_803CAB2C;
extern SItem lbl_803CAAE0;
#endif

/* .data 0x8037B268-0x8037B4CC: menu command lists (zero-terminated) and process scripts, in address
   order. An object at a symbols.txt label is a global of that name, because other units reference it
   (fn_8004A8EC, fn_8004AD18, fn_8004B03C, fn_8004B120, fn_8004C504, ...); the others are file statics
   named after their offset in the block. */
#if !TARGET_PC
void* lbl_8037B268[] = {
    &lbl_804CB2DC, &lbl_804CB2E0, &lbl_804CB35C, &lbl_804CB340, &lbl_804CB2E4, &lbl_804CB2E8,
    &lbl_804CB2F0, &lbl_804CB300, &lbl_804CB304, &lbl_804CB308, &lbl_804CB30C, &lbl_804CB334,
    &lbl_804CB310, &lbl_804CB314, &lbl_804CB318, &lbl_804CB31C, &lbl_804CB348, &lbl_804CB344,
    &lbl_804CB2F8, &lbl_804CB350, &lbl_804CB358, &lbl_804CB38C, &lbl_804CB320, &lbl_804CB324,
    &lbl_804CB32C, &lbl_804CB330, &lbl_804CB338, &lbl_804CB33C, &lbl_804CB37C, &lbl_804CB380,
    &lbl_804CB2EC, &lbl_804CB36C, &lbl_804CB384, &lbl_804CB364, &lbl_804CB368, &lbl_804CB2D8,
    0,
};
void* lbl_8037B2FC[] = {
    &lbl_804CB364, &lbl_804CB368, 0,
};
#endif
static void* sList0A0[] = {
    &lbl_804CB390, &lbl_804CB390, &lbl_804CB390, &lbl_804CB390, &lbl_804CB390, &lbl_804CB390,
    &lbl_804CB390, 0,
};
static void* sList0C0[] = {
    &lbl_804CB398, &lbl_804CB398, &lbl_804CB398, &lbl_804CB398, &lbl_804CB398, &lbl_804CB398,
    &lbl_804CB398, 0,
};
#if !TARGET_PC
void* lbl_8037B348[] = {
    (void*)0x200F, (void*)fn_8004A9F0, (void*)0x100A, (void*)0x200F, (void*)fn_8004AA9C, 0,
};
#endif
static void* sList0F8[] = {
    &lbl_804CB39C, &lbl_804CB3A0, &lbl_804CB3A4, &lbl_804CB3A8, &lbl_804CB3AC, 0,
};
static void* sList110[] = {
    &lbl_804CB3B8, &lbl_804CB3B8, &lbl_804CB3B8, &lbl_804CB3B8, &lbl_804CB3B8, &lbl_804CB3B8,
    &lbl_804CB3B8, 0,
};
static void* sList130[] = {
    &lbl_804CB3BC, &lbl_804CB3C0, 0,
};
static void* sList13C[] = {
    &lbl_804CB3C4, &lbl_804CB3C8, 0,
};
static void* sList148[] = {
    &lbl_804CB3C4, &lbl_804CB3CC, 0,
};
static void* sList158[] = {
    &lbl_804CB3D0, &lbl_804CB3D0, &lbl_804CB3D0, &lbl_804CB3D0, &lbl_804CB3D0, &lbl_804CB3D0,
    &lbl_804CB3D0, 0,
};
static void* sList178[] = {
    &lbl_804CB3D4, &lbl_804CB3D4, &lbl_804CB3D4, &lbl_804CB3D4, &lbl_804CB3D4, &lbl_804CB3D4,
    &lbl_804CB3D4, 0,
};
static void* sList198[] = {
    &lbl_804CB3DC, &lbl_804CB3DC, &lbl_804CB3DC, &lbl_804CB3DC, &lbl_804CB3DC, &lbl_804CB3DC,
    &lbl_804CB3DC, &lbl_804CB3DC, 0,
};
#if !TARGET_PC
void* lbl_8037B428[] = {
    (void*)0x2004, (void*)fn_8004AC78, (void*)0x200F, (void*)fn_8004AB40, (void*)0x100A, (void*)0x200F,
    (void*)fn_8004AB54, (void*)0x100A, (void*)0x200F, (void*)fn_8004AB98, (void*)0x200F, (void*)fn_8004AC84,
    (void*)0x100A, (void*)0x200F, (void*)fn_8004ACD8, 0,
};
#endif
static void* sList200[] = {
    &lbl_804CB3F0, &lbl_804CB3F0, &lbl_804CB3F0, &lbl_804CB3F0, &lbl_804CB3F0, &lbl_804CB3F0,
    &lbl_804CB3F0, &lbl_804CB3F0, &lbl_804CB3F0, 0,
};
#if !TARGET_PC
void* lbl_8037B490[] = {
    (void*)0x2003, lbl_80361B28, (void*)0x100A, (void*)0x200F, (void*)fn_8004AEF0, (void*)0x100A,
    (void*)0xA1001, (void*)0x200F, (void*)fn_8004AF00, (void*)0x100A, (void*)0x200F, (void*)fn_8004AF14,
    (void*)0x200F, (void*)fn_8004AFB8, 0,
};
#endif

/* .bss 0x803CAA20-0x803CAB38, in address order (same rule for the names) */
#if !TARGET_PC
MenuObj lbl_803CAA20, lbl_803CAA2C, lbl_803CAA38, lbl_803CAA44, lbl_803CAA50, lbl_803CAA5C, lbl_803CAA68;
MenuObj lbl_803CAA74, lbl_803CAA80, lbl_803CAA8C, lbl_803CAA98, lbl_803CAAA4, lbl_803CAAB0, lbl_803CAABC;
MenuObj lbl_803CAAC8;
#endif
static SChain sChain;
#if !TARGET_PC
SItem lbl_803CAAE0;
MenuObj lbl_803CAB08, lbl_803CAB14, lbl_803CAB20, lbl_803CAB2C;
#endif

template <class T> static inline void CtorCmd0(T* o) { o->vt = vtCmd0; }
template <class T> static inline void CtorCmd(T* o) { CtorCmd0(o); o->vt = vtCmd; }
template <class T> static inline void CtorCmdX(T* o) { CtorCmd(o); o->vt = vtCmdX; }
template <class T> static inline void CtorCmdY(T* o) { CtorCmd(o); o->vt = vtCmdY; }
template <class T> static inline void CtorCmdZ(T* o) { CtorCmd0(o); o->vt = vtCmdZ; }
template <class T> static inline void CtorCmdW(T* o) { CtorCmd0(o); o->vt = vtCmdW; }

template <class T> static inline void CtorMenu0(T* o, void* l) { o->vt = lbl_80383F28; o->list = l; }
template <class T> static inline void CtorMenu(T* o, void* l) { CtorMenu0(o, l); o->vt = lbl_803804E4; }
static inline void CtorMenuP(MenuObj* o, void* l) { CtorMenu(o, l); o->vt = vtMenuP; o->a = 0; o->b = 1; }
static inline void CtorMenuList(MenuObj* o, void* l) { CtorMenuP(o, l); o->vt = lbl_8037BD14; }
static inline void CtorMenuV(MenuObj* o, void* l) { CtorMenu(o, l); o->vt = lbl_80380238; }
static inline void CtorMenuW(MenuObj* o, void* l) { CtorMenu(o, l); o->vt = lbl_80380050; }
static inline void CtorMenuU(MenuObj* o, void* l) { CtorMenuW(o, l); o->vt = vtMenuU; }
static inline void CtorItemRef(ItemRef* r, u8* p)
{
    r->p = p;
    r->kind = 2;
    r->flag = 0;
    if (r->p) {
        r->flag = r->p[0x20] == 0;
    }
}

#pragma use_lmw_stmw on
void fn_8004B870(void)
{
    CtorCmd(&lbl_804CB2D8);
    lbl_804CB2D8.vt = lbl_8037D210;
    CtorCmd(&lbl_804CB2DC);
    lbl_804CB2DC.vt = lbl_8037D1B8;
    CtorCmd(&lbl_804CB2E0);
    lbl_804CB2E0.vt = lbl_8037D160;
    CtorCmd(&lbl_804CB2E4);
    lbl_804CB2E4.vt = lbl_8037CEE0;
    CtorCmd(&lbl_804CB2E8);
    lbl_804CB2E8.vt = lbl_8037CE88;
    CtorCmd(&lbl_804CB2EC);
    lbl_804CB2EC.vt = lbl_8037CE30;
    CtorCmdX(&lbl_804CB2F0);
    lbl_804CB2F0.vt = lbl_8037CDD8;
    CtorCmdX(&lbl_804CB2F8);
    lbl_804CB2F8.vt = lbl_8037CD80;
    CtorCmdX(&lbl_804CB300);
    lbl_804CB300.vt = lbl_8037CD28;
    CtorCmdX(&lbl_804CB304);
    lbl_804CB304.vt = lbl_8037CCD0;
    CtorCmdX(&lbl_804CB308);
    lbl_804CB308.vt = lbl_8037CC78;
    CtorCmdX(&lbl_804CB30C);
    lbl_804CB30C.vt = lbl_8037CC20;
    CtorCmd(&lbl_804CB310);
    lbl_804CB310.vt = lbl_8037CBC8;
    CtorCmd(&lbl_804CB314);
    lbl_804CB314.vt = lbl_8037C858;
    CtorCmd(&lbl_804CB318);
    lbl_804CB318.vt = lbl_8037C648;
    CtorCmd(&lbl_804CB31C);
    lbl_804CB31C.vt = lbl_8037C8B0;
    CtorCmd(&lbl_804CB320);
    lbl_804CB320.vt = lbl_8037CB70;
    CtorCmd(&lbl_804CB324);
    lbl_804CB324.vt = lbl_8037CB18;
    CtorCmd(&lbl_804CB328);
    lbl_804CB328.vt = lbl_8037CAC0;
    CtorCmd(&lbl_804CB32C);
    lbl_804CB32C.vt = lbl_8037CA68;
    CtorCmd(&lbl_804CB330);
    lbl_804CB330.vt = lbl_8037CA10;
    CtorCmd(&lbl_804CB334);
    lbl_804CB334.vt = lbl_8037C9B8;
    CtorCmd(&lbl_804CB338);
    lbl_804CB338.vt = lbl_8037C960;
    CtorCmd(&lbl_804CB33C);
    lbl_804CB33C.vt = lbl_8037C908;
    CtorCmd(&lbl_804CB340);
    lbl_804CB340.vt = lbl_8037D0B0;
    CtorCmdY(&lbl_804CB344);
    lbl_804CB344.vt = lbl_8037D04C;
    CtorCmdY(&lbl_804CB348);
    lbl_804CB348.vt = lbl_8037CFE8;
    CtorCmd(&lbl_804CB350);
    lbl_804CB350.vt = lbl_8037CF90;
    CtorCmd(&lbl_804CB358);
    lbl_804CB358.vt = lbl_8037CF38;
    CtorCmd(&lbl_804CB35C);
    lbl_804CB35C.vt = lbl_8037D108;
    CtorCmd(&lbl_804CB360);
    lbl_804CB360.vt = lbl_8037C800;
    CtorCmd(&lbl_804CB364);
    lbl_804CB364.vt = lbl_8037C438;
    CtorCmd(&lbl_804CB368);
    lbl_804CB368.vt = lbl_8037C3E0;
    CtorCmd(&lbl_804CB36C);
    lbl_804CB36C.vt = lbl_8037C7A8;
    CtorCmd(&lbl_804CB370);
    lbl_804CB370.vt = lbl_8037C750;
    CtorCmd(&lbl_804CB374);
    lbl_804CB374.vt = lbl_8037C6F8;
    CtorCmd(&lbl_804CB378);
    lbl_804CB378.vt = lbl_8037C6A0;
    CtorCmd(&lbl_804CB37C);
    lbl_804CB37C.vt = lbl_8037C5F0;
    CtorCmd(&lbl_804CB380);
    lbl_804CB380.vt = lbl_8037C598;
    CtorCmd(&lbl_804CB384);
    lbl_804CB384.vt = lbl_8037C540;
    CtorCmd(&lbl_804CB388);
    lbl_804CB388.vt = lbl_8037C4E8;
    CtorCmd(&lbl_804CB38C);
    lbl_804CB38C.vt = lbl_8037C490;
    CtorMenuList(&lbl_803CAA20, lbl_8037B268);
    CtorMenuList(&lbl_803CAA2C, lbl_8037B2FC);
    CtorCmdW(&lbl_804CB390);
    lbl_804CB390.vt = lbl_8037C388;
    CtorMenuV(&lbl_803CAA38, sList0A0);
    CtorCmdW(&lbl_804CB394);
    lbl_804CB394.vt = lbl_8037C330;
    CtorMenuV(&lbl_803CAA44, lbl_804CA0C8);
    lbl_803CAA44.vt = lbl_8037BC80;
    CtorCmdW(&lbl_804CB398);
    lbl_804CB398.vt = lbl_8037C2D8;
    CtorMenuV(&lbl_803CAA50, sList0C0);
    CtorCmd(&lbl_804CB39C);
    lbl_804CB39C.vt = lbl_8037C280;
    CtorCmd(&lbl_804CB3A0);
    lbl_804CB3A0.vt = lbl_8037C228;
    CtorCmd(&lbl_804CB3A4);
    lbl_804CB3A4.vt = lbl_8037C1D0;
    CtorCmd(&lbl_804CB3A8);
    lbl_804CB3A8.vt = lbl_8037C178;
    CtorCmd(&lbl_804CB3AC);
    lbl_804CB3AC.vt = lbl_8037C120;
    CtorMenu(&lbl_804CB3B0, sList0F8);
    CtorCmdW(&lbl_804CB3B8);
    lbl_804CB3B8.vt = lbl_8037C0C8;
    CtorMenuV(&lbl_803CAA5C, sList110);
    CtorCmdZ(&lbl_804CB3BC);
    lbl_804CB3BC.vt = lbl_8037C070;
    CtorCmdZ(&lbl_804CB3C0);
    lbl_804CB3C0.vt = lbl_8037C018;
    CtorMenuW(&lbl_803CAA68, sList130);
    lbl_803CAA68.vt = lbl_8037BBEC;
    CtorCmdZ(&lbl_804CB3C4);
    lbl_804CB3C4.vt = lbl_8037BFC0;
    CtorCmdZ(&lbl_804CB3C8);
    lbl_804CB3C8.vt = lbl_8037BF68;
    CtorCmdZ(&lbl_804CB3CC);
    lbl_804CB3CC.vt = lbl_8037BF10;
    CtorMenuU(&lbl_803CAA74, sList13C);
    lbl_803CAA74.vt = lbl_8037BB50;
    CtorMenuU(&lbl_803CAA80, sList13C);
    lbl_803CAA80.vt = lbl_8037BAB4;
    CtorMenuU(&lbl_803CAA8C, sList13C);
    lbl_803CAA8C.vt = lbl_8037BA18;
    CtorMenuW(&lbl_803CAA98, sList13C);
    lbl_803CAA98.vt = lbl_8037B984;
    CtorMenuW(&lbl_803CAAA4, sList13C);
    lbl_803CAAA4.vt = lbl_8037B8F0;
    CtorMenuU(&lbl_803CAAB0, sList13C);
    lbl_803CAAB0.vt = lbl_8037B854;
    CtorCmdW(&lbl_804CB3D0);
    lbl_804CB3D0.vt = lbl_8037BEB8;
    CtorMenuV(&lbl_803CAABC, sList158);
    lbl_803CAABC.vt = lbl_8037B7C0;
    CtorCmdW(&lbl_804CB3D4);
    lbl_804CB3D4.vt = lbl_8037BE60;
    CtorMenuV(&lbl_803CAAC8, sList178);
    lbl_803CAAC8.vt = lbl_8037B72C;
    fn_80111B34(&lbl_803CAAE0);
    __register_global_object(&lbl_803CAAE0, fn_80111C24, &sChain);
    CtorMenuU(&lbl_803CAB08, sList148);
    lbl_803CAB08.vt = lbl_8037B690;
    CtorCmdW(&lbl_804CB3DC);
    lbl_804CB3DC.vt = lbl_8037BE08;
    CtorMenuV(&lbl_803CAB14, sList198);
    lbl_803CAB14.vt = lbl_8037B5FC;
    CtorItemRef(&lbl_804CB3E8, 0);
    CtorMenuU(&lbl_803CAB20, sList148);
    lbl_803CAB20.vt = lbl_8037B560;
    CtorCmd0(&lbl_804CB3F0);
    lbl_804CB3F0.vt = lbl_8037BDA8;
    CtorMenu(&lbl_803CAB2C, sList200);
    lbl_803CAB2C.vt = lbl_8037B4CC;
}
#pragma use_lmw_stmw reset
}
