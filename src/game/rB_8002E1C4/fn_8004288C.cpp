/* fn_8004288C: static initialiser of the unit at 0x80042914. Round m1, exact
   (check with --symbol-map fn_8004288C.symbols.json: "...bss.0" = lbl_803CA720).
   Hand-written stand-in for the compiler's __sinit of roughly

       static A a;                  // lbl_804CB188, vtable lbl_80379E44 at +4
       static B b;                  // lbl_804CB190, B : A, vtable lbl_80379E10 at +4
       static ObjA sObjA;           // lbl_803CA720+0xa0, vtable lbl_80379888 at +4
       static ObjB sObjB;           // +0xb8, vtable lbl_80379DD8 at +4
       static Item sItem;           // +0xe0, ctor fn_80111B34, dtor fn_80111C24

   What made it exact (from equiv/fn_8004288C.cpp, sched): every constructor
   first runs a base constructor whose vtable store dies, and the class at
   lbl_804CB190 derives from the class at lbl_804CB188 (its constructor runs
   A's constructor, storing lbl_80379E44, before its own store).
   The 0xa0 bytes in front of sObjA are the state objects of fn_8003CD54 ..
   fn_8003DCAC, defined once for the unit in statefn_bss.h. Port caveat: sChain
   is the compiler's destructor-chain record. Use real static objects.

   This file also holds the other data of the original source, whose functions lie
   at 0x800399B0..0x80042AE8: the class tables, the process scripts, the strings
   and the variables, each section in address order. The functions before this one
   and those of other link units (0x800399B0..0x8003CD54, 0x80042AC4, 0x80042AD0)
   declare them extern. The comments call a range by the menu command that starts
   it (MMM_, in the process lbl_8037A1E8) or by its item (fn_801C864C.cpp,
   fn_801C9E98.cpp). */
#include "game/rB_8002E1C4/statefn_bss.h"

struct SChain { void* next; void* dtor; void* obj; };

extern "C" {
void __register_global_object(void* o, void* dtor, void* chain);
void fn_80111B34(void*);
void fn_80111C24(void*, int);

/* Named as in symbols.txt: other files of the unit use them */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern RangeAttackVt lbl_80379888, lbl_80379DD8;
extern RangeStateVt lbl_80379E10, lbl_80379E44;
extern StateObj lbl_804CB188, lbl_804CB190;
extern AttackStateObj lbl_803CA7C0, lbl_803CA7D8;
static SChain sChain;
extern Item lbl_803CA800;
#else

/* .rodata: names of the two processes below. The string pool (statefn_str.h) follows them. */
extern const char lbl_80361590[] = "E_WarpDest";
extern const char lbl_8036159C[] = "E_StoneDest";

/* ---- .data 0x80379518..0x80379F58 */

/* Filters: visitUnit, visitTile. The comments name the function that runs the filter. */
void fn_80039A34(void);
void fn_8003B6D0(void); void fn_8003B744(void); void fn_8003B7E0(void); void fn_8003B8B0(void);
void fn_8003B8EC(void); void fn_8003B988(void); void fn_8003BA04(void); void fn_8003BA94(void);
void fn_8003BAFC(void); void fn_8003BB6C(void); void fn_8003BBFC(void); void fn_8003BCB4(void);
void fn_8003BD1C(void); void fn_8003BDDC(void); void fn_8003BE9C(void); void fn_8003BF5C(void);
void fn_8003BFF0(void); void fn_8003C078(void); void fn_8003C0F0(void); void fn_8003C1A8(void);
void fn_8003C234(void); void fn_8003C320(void); void fn_8003C3F0(void); void fn_8003C468(void);
void fn_8003C4F0(void); void fn_8003C584(void); void fn_8003C668(void); void fn_8003C6FC(void);
void fn_8003C7A0(void); void fn_8003C924(void); void fn_8003C9A8(void);
void fn_8003CA18(void); void fn_8003CA1C(void); /* both empty */

/* fn_8003B574: MMM_EVILEYE */
__declspec(weak) RangeFilterVt lbl_80379518 = { 0, 0, fn_8003B6D0, fn_8003CA1C };
/* fn_8003B514: MMM_HEALHAND */
__declspec(weak) RangeFilterVt lbl_80379528 = { 0, 0, fn_8003B744, fn_8003CA1C };
/* fn_8003B3DC: free tiles beside the unit, for an item that is put down */
__declspec(weak) RangeFilterVt lbl_80379538 = { 0, 0, fn_8003CA18, fn_8003B7E0 };
/* fn_8003B298: units beside a tile */
__declspec(weak) RangeFilterVt lbl_80379548 = { 0, 0, fn_8003CA18, fn_8003B8B0 };
/* fn_8003B244: MMM_FULLRECOVER */
__declspec(weak) RangeFilterVt lbl_80379558 = { 0, 0, fn_8003B8EC, fn_8003CA1C };
/* fn_8003B1F0: MMM_VALIANT */
__declspec(weak) RangeFilterVt lbl_80379568 = { 0, 0, fn_8003B988, fn_8003CA1C };
/* fn_8003B19C: MMM_SORROW */
__declspec(weak) RangeFilterVt lbl_80379578 = { 0, 0, fn_8003BA04, fn_8003CA1C };
/* fn_8003B148: MMM_BLISS */
__declspec(weak) RangeFilterVt lbl_80379588 = { 0, 0, fn_8003BA94, fn_8003CA1C };
/* fn_8003B0F4: MMM_CHANT */
__declspec(weak) RangeFilterVt lbl_80379598 = { 0, 0, fn_8003BAFC, fn_8003CA1C };
/* fn_8003B0A0: roar */
__declspec(weak) RangeFilterVt lbl_803795A8 = { 0, 0, fn_8003BB6C, fn_8003CA1C };
/* fn_8003B04C: Hammerne */
__declspec(weak) RangeFilterVt lbl_803795B8 = { 0, 0, fn_8003BBFC, fn_8003CA1C };
/* fn_8003AFF8: MShield, Warp */
__declspec(weak) RangeFilterVt lbl_803795C8 = { 0, 0, fn_8003BCB4, fn_8003CA1C };
/* fn_8003AEEC, fn_8003ADE0: the tiles beside the unit with the map actions 0x3B and 0x37 */
__declspec(weak) RangeFilterVt lbl_803795D8 = { 0, 0, fn_8003CA18, fn_8003BD1C };
__declspec(weak) RangeFilterVt lbl_803795E8 = { 0, 0, fn_8003CA18, fn_8003BDDC };
/* fn_8003AA60, fn_8003AB90, fn_8003ACB8: doors and chests */
__declspec(weak) RangeFilterVt lbl_803795F8 = { 0, 0, fn_8003CA18, fn_8003BE9C };
/* fn_8003A90C: Rescue */
__declspec(weak) RangeFilterVt lbl_80379608 = { 0, 0, fn_8003BF5C, fn_8003CA1C };
/* fn_8003A7B8: Sleep, Silence, Berserk */
__declspec(weak) RangeFilterVt lbl_80379618 = { 0, 0, fn_8003BFF0, fn_8003CA1C };
/* fn_8003A664: Rest */
__declspec(weak) RangeFilterVt lbl_80379628 = { 0, 0, fn_8003C078, fn_8003CA1C };
/* fn_8003A510: Matrona */
__declspec(weak) RangeFilterVt lbl_80379638 = { 0, 0, fn_8003C0F0, fn_8003CA1C };
/* fn_8003A3BC: Heal */
__declspec(weak) RangeFilterVt lbl_80379648 = { 0, 0, fn_8003C1A8, fn_8003CA1C };
/* fn_8003A368: MMM_STEAL */
__declspec(weak) RangeFilterVt lbl_80379658 = { 0, 0, fn_8003C234, fn_8003CA1C };
/* fn_8003A30C: MMM_GREET */
__declspec(weak) RangeFilterVt lbl_80379668 = { 0, 0, fn_8003C320, fn_8003CA1C };
/* fn_8003A2A4: MMM_TALK */
__declspec(weak) RangeFilterVt lbl_80379678 = { 0, 0, fn_8003C3F0, fn_8003CA1C };
/* fn_8003A250: MMM_CRECV */
__declspec(weak) RangeFilterVt lbl_80379688 = { 0, 0, fn_8003C468, fn_8003CA1C };
/* fn_8003A1FC: MMM_CSEND */
__declspec(weak) RangeFilterVt lbl_80379698 = { 0, 0, fn_8003C4F0, fn_8003CA1C };
/* fn_8003A0C4: MMM_DROPOFF */
__declspec(weak) RangeFilterVt lbl_803796A8 = { 0, 0, fn_8003CA18, fn_8003C584 };
/* fn_8003A03C: MMM_RESCUE */
__declspec(weak) RangeFilterVt lbl_803796B8 = { 0, 0, fn_8003C668, fn_8003CA1C };
/* fn_80039FB4: MMM_CATCH */
__declspec(weak) RangeFilterVt lbl_803796C8 = { 0, 0, fn_8003C6FC, fn_8003CA1C };
/* fn_80039F2C: MMM_TACKLE1, MMM_TACKLE2 */
__declspec(weak) RangeFilterVt lbl_803796D8 = { 0, 0, fn_8003C7A0, fn_8003CA1C };
/* fn_80039D6C: MMM_SH */
__declspec(weak) RangeFilterVt lbl_803796E8 = { 0, 0, fn_8003C924, fn_8003CA1C };
/* fn_80039C40: MMM_FRAGT (objects of the map that break) */
__declspec(weak) RangeFilterVt lbl_803796F8 = { 0, 0, fn_8003C924, fn_8003C9A8 };
/* fn_80039AE4: MMM_ATTACK, MMM_FLUTTER, Card */
__declspec(weak) RangeFilterVt lbl_80379708 = { 0, 0, fn_8003C924, fn_8003CA1C };
/* fn_800399B0: MMM_ITRADE */
__declspec(weak) RangeFilterVt lbl_80379718 = { 0, 0, fn_80039A34, fn_8003CA1C };

/* Processes in which the player picks any tile of a range */
void fn_8003D484(void); void fn_8003D564(void);
void fn_8003F7A0(void); void fn_8003F898(void); void fn_8003F918(void);
void fn_800527F8(void);

/* where Warp and Rewarp put the unit (fn_8003D5D8, fn_8003D638) */
void* lbl_80379728[] = {
    (void*)0x2003, (void*)lbl_80361590,
    (void*)0x1001,                     /* label 0 */
    (void*)0x100A,                     /* next frame */
    (void*)0x200F, (void*)fn_8003D484, /* A or B button: goes to label 0x63 */
    (void*)0x200F, (void*)fn_800527F8, /* moves the cursor */
    (void*)0x100C,                     /* goto label 0 */
    (void*)0x631001,                   /* label 0x63 */
    (void*)0x200F, (void*)fn_8003D564, /* takes the tile */
    (void*)0x1206,                     /* waits for the camera */
    0,
};

/* where an onager shoots (fn_8003FA9C) */
void* lbl_80379760[] = {
    (void*)0x2003, (void*)lbl_8036159C,
    (void*)0x200F, (void*)fn_8003F898, /* shows the range */
    (void*)0x1206,                     /* waits for the camera */
    (void*)0x1001,                     /* label 0 */
    (void*)0x100A,                     /* next frame */
    (void*)0x200F, (void*)fn_8003F7A0, /* A or B button: goes to label 0x63 */
    (void*)0x200F, (void*)fn_800527F8, /* moves the cursor */
    (void*)0x200F, (void*)fn_8003F918, /* preview of the battle with the unit on the tile */
    (void*)0x100C,                     /* goto label 0 */
    (void*)0x631001,                   /* label 0x63 */
    (void*)0x200F, (void*)fn_8003D564, /* takes the tile */
    (void*)0x1206,                     /* waits for the camera */
    0,
};

/* Ranges in which the player picks a target. The base class (its table is lbl_80383AF0, in the file of
 * fn_800D042C) does the common part and most classes only draw a window (v2C). The comments name the
 * function that starts the range. */
void fn_800CFD80(void); void fn_800CFE3C(void); void fn_800CFE40(void); void fn_800CFEA8(void);
void fn_800CFEC0(void); void fn_800D0258(void); void fn_800D0788(void);
void fn_80042AD0(void); void fn_80042ADC(void); void fn_80042AE0(void); void fn_80042AE4(void);
void fn_8003FE10(void); void fn_8003FF08(void); void fn_800401B0(void); void fn_800402C0(void);
void fn_800403C4(void); void fn_8004046C(void); void fn_80040598(void); void fn_800405A4(void);
void fn_8004068C(void); void fn_800406D0(void); void fn_80040738(void); void fn_8004087C(void);
void fn_800409E8(void); void fn_80040AA0(void); void fn_80040BE0(void); void fn_80040D4C(void);
void fn_80040E04(void); void fn_80040F44(void); void fn_800410B0(void); void fn_80041168(void);
void fn_800412A8(void); void fn_80041414(void); void fn_800414CC(void); void fn_80041598(void);
void fn_80041704(void); void fn_800417BC(void); void fn_800417C8(void); void fn_80041894(void);
void fn_800418C8(void); void fn_800418D4(void); void fn_800419A8(void); void fn_80041AA0(void);
void fn_80041C04(void); void fn_80041D44(void); void fn_80041E88(void); void fn_80041FCC(void);
void fn_80042098(void); void fn_80042190(void); void fn_8004225C(void); void fn_800423F0(void);
void fn_80042584(void); void fn_8004270C(void); void fn_80042914(void); void fn_800429EC(void);
void fn_800429F8(void); void fn_80042AC4(void);

/* fn_8003FDAC: MMM_EVILEYE */
__declspec(weak) RangeStateVt lbl_803797AC = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_8003FE10, fn_80042AD0,
};
/* fn_8003FC90: MMM_HEALHAND */
__declspec(weak) RangeStateVt lbl_803797E0 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_8003FF08, fn_80042AD0,
};
/* Attacks. They show the preview of the battle (v0C .. v1C, v2C). */
/* fn_8003FB34: MMM_FLUTTER */
__declspec(weak) RangeAttackVt lbl_80379818 = {
    { 0, 0, fn_800D0788, fn_800402C0, fn_800401B0, fn_800403C4, fn_800CFEA8, fn_8004046C,
      fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800405A4, fn_80042AD0 },
    fn_8004068C,
};
/* fn_8003FA9C: MMM_SH */
__declspec(weak) RangeAttackVt lbl_80379850 = {
    { 0, 0, fn_800D0788, fn_800402C0, fn_800401B0, fn_800403C4, fn_800CFEA8, fn_8004046C,
      fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800405A4, fn_80042AD0 },
    fn_800406D0,
};
/* lbl_803CA7C0: MMM_ATTACK, MMM_FRAGT */
__declspec(weak) RangeAttackVt lbl_80379888 = {
    { 0, 0, fn_800D0788, fn_800402C0, fn_800401B0, fn_800403C4, fn_800CFEA8, fn_8004046C,
      fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800405A4, fn_80042AD0 },
    fn_80040598,
};
/* Songs. Each one has two ranges: for one target (the second table), and for the target and the unit
 * on the opposite side, whose tiles it marks (v0C, v1C). */
/* fn_8003DCAC, fn_8003DBEC: MMM_FULLRECOVER */
__declspec(weak) RangeStateVt lbl_803798C0 = {
    0, 0, fn_800D0788, fn_800409E8, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_8004087C,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80040738, fn_80042AD0,
};
__declspec(weak) RangeStateVt lbl_803798F4 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80040738, fn_80042AD0,
};
/* fn_8003DB34, fn_8003DA7C: MMM_VALIANT */
__declspec(weak) RangeStateVt lbl_80379928 = {
    0, 0, fn_800D0788, fn_80040D4C, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80040BE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80040AA0, fn_80042AD0,
};
__declspec(weak) RangeStateVt lbl_8037995C = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80040AA0, fn_80042AD0,
};
/* fn_8003D9C4, fn_8003D90C: MMM_SORROW */
__declspec(weak) RangeStateVt lbl_80379990 = {
    0, 0, fn_800D0788, fn_800410B0, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80040F44,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80040E04, fn_80042AD0,
};
__declspec(weak) RangeStateVt lbl_803799C4 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80040E04, fn_80042AD0,
};
/* fn_8003D854, fn_8003D79C: MMM_BLISS */
__declspec(weak) RangeStateVt lbl_803799F8 = {
    0, 0, fn_800D0788, fn_80041414, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_800412A8,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80041168, fn_80042AD0,
};
__declspec(weak) RangeStateVt lbl_80379A2C = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80041168, fn_80042AD0,
};
/* fn_8003D738, fn_8003D6D4: MMM_CHANT */
__declspec(weak) RangeStateVt lbl_80379A60 = {
    0, 0, fn_800D0788, fn_80041704, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80041598,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800414CC, fn_80042AD0,
};
__declspec(weak) RangeStateVt lbl_80379A94 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800414CC, fn_80042AD0,
};
/* fn_8003D408: Hammerne */
__declspec(weak) RangeStateVt lbl_80379AC8 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800417C8, fn_800417BC,
};
/* fn_8003D234, fn_8003D2A8, fn_8003D30C: Unlock and the keys, MMM_TBOX, MMM_DOOR (a tile, no window) */
__declspec(weak) RangeStateVt lbl_80379AFC = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_80041894, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80042AE4, fn_80042AD0,
};
/* fn_8003D1D0: MMM_STEAL */
__declspec(weak) RangeStateVt lbl_80379B30 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800418D4, fn_800418C8,
};
/* fn_8003D154: Sleep, Silence, Berserk */
__declspec(weak) RangeStateVt lbl_80379B64 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800419A8, fn_80042AD0,
};
/* fn_8003D09C: MShield */
__declspec(weak) RangeStateVt lbl_80379B98 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80041AA0, fn_80042AD0,
};
/* fn_8003CFD4: Rest */
__declspec(weak) RangeStateVt lbl_80379BCC = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80041C04, fn_80042AD0,
};
/* fn_8003CE54: Matrona */
__declspec(weak) RangeStateVt lbl_80379C00 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80041D44, fn_80042AD0,
};
/* fn_8003CD54: Heal */
__declspec(weak) RangeStateVt lbl_80379C34 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80041E88, fn_80042AD0,
};
/* fn_8003CCE4: MMM_ITRADE */
__declspec(weak) RangeStateVt lbl_80379C68 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80041FCC, fn_80042AD0,
};
/* fn_8003CC80: MMM_CATCH */
__declspec(weak) RangeStateVt lbl_80379C9C = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80042098, fn_80042AD0,
};
/* fn_8003CC1C: MMM_DROPOFF */
__declspec(weak) RangeStateVt lbl_80379CD0 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80042190, fn_80042AD0,
};
/* fn_8003CBB8: MMM_CSEND */
__declspec(weak) RangeStateVt lbl_80379D04 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_8004225C, fn_80042AD0,
};
/* fn_8003CB54: MMM_CRECV */
__declspec(weak) RangeStateVt lbl_80379D38 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800423F0, fn_80042AD0,
};
/* fn_8003CAF0: MMM_RESCUE */
__declspec(weak) RangeStateVt lbl_80379D6C = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_80042584, fn_80042AD0,
};
/* fn_8003CA20, fn_8003CA88: MMM_TACKLE1, MMM_TACKLE2 */
__declspec(weak) RangeStateVt lbl_80379DA0 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_8004270C, fn_80042AD0,
};
/* lbl_803CA7D8: attack with a Card */
__declspec(weak) RangeAttackVt lbl_80379DD8 = {
    { 0, 0, fn_800D0788, fn_800402C0, fn_800401B0, fn_800403C4, fn_800CFEA8, fn_80042914,
      fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800405A4, fn_80042AD0 },
    fn_800429EC,
};
/* lbl_804CB190: the unit that Warp moves; it derives from the class of the next table */
__declspec(weak) RangeStateVt lbl_80379E10 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800429F8, fn_80042AC4,
};
/* lbl_804CB188: MMM_TALK, MMM_GREET, Rescue, roar */
__declspec(weak) RangeStateVt lbl_80379E44 = {
    0, 0, fn_800D0788, fn_800CFD80, fn_800CFE3C, fn_800CFE40, fn_800CFEA8, fn_80042AE0,
    fn_80042ADC, fn_800CFEC0, fn_800D0258, fn_800429F8, fn_80042AD0,
};

/* Strings of the virtual functions. The compiler does not pool the strings of an inline function: each
 * one is a writable object of its own, the last one of a function first. */
char lbl_80379E78[] = "IID_FLUTTER";            /* fn_8004068C */
char lbl_80379E84[] = "EID_4TIMES";             /* fn_800402C0 */
char lbl_80379E90[] = "EID_2TIMES";
char lbl_80379E9C[] = "window/btl_mae/btl_mae";
char lbl_80379EB4[] = "window/btl_mae/btl_mae"; /* fn_800401B0 */
char lbl_80379ECC[] = "window/btl_mae/btl_mae"; /* fn_80040288 */
char lbl_80379EE8[] = "SFX_SYS_SELECT1";        /* fn_800417BC */
char lbl_80379EF8[] = "SFX_SYS_SELECT1";        /* fn_800418C8 */
char lbl_80379F08[] = "MD_AFTER_SEND";          /* fn_8004225C */
char lbl_80379F18[] = "MD_AFTER_SEND";          /* fn_800423F0 */
char lbl_80379F28[] = "MD_AFTER_RESCUE";        /* fn_80042584 */
char lbl_80379F38[] = "SFX_SYS_SELECT1";        /* fn_80042AC4 */
char lbl_80379F48[] = "SFX_SYS_SELECT4";        /* fn_80042AD0 */

/* .sdata 0x804CA088..0x804CA0A0: the short ones */
char lbl_804CA088[] = ".cms"; /* fn_800402C0 */
char lbl_804CA090[] = ".cms"; /* fn_800401B0 */
char lbl_804CA098[] = ".cms"; /* fn_80040288 */

/* ---- .sbss 0x804CB188..0x804CB2D0: the two objects of the initialiser, then the static object of each
 * function behind its guard. Where the guard stands alone, the object is larger and lies in .bss. */
StateObj lbl_804CB188;
StateObj lbl_804CB190;
s8 lbl_804CB198; /* fn_8003CA20 */
StateObj lbl_804CB1A0;
s8 lbl_804CB1A8; /* fn_8003CA88 */
StateObj lbl_804CB1B0;
s8 lbl_804CB1B8; /* fn_8003CAF0 */
StateObj lbl_804CB1C0;
s8 lbl_804CB1C8; /* fn_8003CB54 */
StateObj lbl_804CB1D0;
s8 lbl_804CB1D8; /* fn_8003CBB8 */
StateObj lbl_804CB1E0;
s8 lbl_804CB1E8; /* fn_8003CC1C */
StateObj lbl_804CB1F0;
s8 lbl_804CB1F8; /* fn_8003CC80 */
StateObj lbl_804CB200;
s8 lbl_804CB208; /* fn_8003CCE4 */
StateObj lbl_804CB210;
s8 lbl_804CB218; /* fn_8003CD54 */
s8 lbl_804CB219; /* fn_8003CE54 */
s8 lbl_804CB21A; /* fn_8003CFD4 */
s8 lbl_804CB21B; /* fn_8003D09C */
s8 lbl_804CB21C; /* fn_8003D154 */
StateObj lbl_804CB220;
s8 lbl_804CB228; /* fn_8003D1D0 */
StateObj lbl_804CB230;
s8 lbl_804CB238; /* fn_8003D234 */
StateObj lbl_804CB240;
s8 lbl_804CB248; /* fn_8003D2A8 */
StateObj lbl_804CB250;
s8 lbl_804CB258; /* fn_8003D30C */
StateObj lbl_804CB260;
s8 lbl_804CB268; /* fn_8003D408 */
StateObj lbl_804CB270;
s8 lbl_804CB278; /* fn_8003D6D4 */
StateObj lbl_804CB280;
s8 lbl_804CB288; /* fn_8003D738 */
StateObj lbl_804CB290;
s8 lbl_804CB298; /* fn_8003D79C */
s8 lbl_804CB299; /* fn_8003D854 */
s8 lbl_804CB29A; /* fn_8003D90C */
s8 lbl_804CB29B; /* fn_8003D9C4 */
s8 lbl_804CB29C; /* fn_8003DA7C */
s8 lbl_804CB29D; /* fn_8003DB34 */
s8 lbl_804CB29E; /* fn_8003DBEC */
s8 lbl_804CB29F; /* fn_8003DCAC */
s8 lbl_804CB2A0; /* fn_8003FA9C */
s8 lbl_804CB2A1; /* fn_8003FB34 */
s8 lbl_804CB2A2; /* fn_8003FBC0 */
StateObj lbl_804CB2A8;
s8 lbl_804CB2B0; /* fn_8003FC28 */
StateObj lbl_804CB2B8;
s8 lbl_804CB2C0; /* fn_8003FC90 */
s8 lbl_804CB2C1; /* fn_8003FDAC */
StateObj lbl_804CB2C8;

/* ---- .bss 0x803CA7C0..0x803CA870, after the objects of statefn_bss.h */
AttackStateObj lbl_803CA7C0; /* sObjA, +0xa0 */
AttackStateObj lbl_803CA7D8; /* sObjB, +0xb8 */
static SChain sChain;        /* +0xd0 */
Item lbl_803CA800;           /* sItem, +0xe0: the item that MMM_FLUTTER and MMM_SH attack with */
AttackStateObj lbl_803CA828; /* fn_8003FA9C */
AttackStateObj lbl_803CA840; /* fn_8003FB34 */
HealStateObj lbl_803CA858;   /* fn_8003FC90 */
#endif

/* base constructor: its vtable store dies at once (see fn_8013157C) */
static inline void* Base(void* o){ ((StateObj*)o)->desc = 0; return o; }
static inline StateObj* Ctor188(StateObj* p){ Base(p); p->desc = &lbl_80379E44; return p; }
static inline StateObj* Ctor190(StateObj* p){ Ctor188(p); p->desc = &lbl_80379E10; return p; }
static inline AttackStateObj* CtorObj(AttackStateObj* p, void* v){ Base(p); p->desc = v; return p; }
void fn_8004288C(void) {
    Ctor188(&lbl_804CB188);
    Ctor190(&lbl_804CB190);
    CtorObj(&lbl_803CA7C0, &lbl_80379888);
    CtorObj(&lbl_803CA7D8, &lbl_80379DD8);
    fn_80111B34(&lbl_803CA800);
    __register_global_object(&lbl_803CA800, fn_80111C24, &sChain);
}
}
