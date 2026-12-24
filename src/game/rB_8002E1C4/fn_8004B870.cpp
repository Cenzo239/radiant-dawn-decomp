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

   All the data of the translation unit is defined here, at its original place. The original reaches the
   command lists, the scripts and the menus from two pooled base registers, and each class table by name.
   symbols.txt shows no user of the class table lbl_8037CFE8 (MMM_DOOR) because this function builds that
   address in a stack slot.
   The vt* names stand for vtables of intermediate classes that no code in the DOL references.
   Port: use real global objects. */
#include "game/rB_8002E1C4/types.h"
#include "game/rA_800068A0/menu_vt.h"

extern "C" {

struct CmdObj { void* vt; };                              /* menu command without data */
struct CmdObj8 { void* vt; u8 m; };                       /* menu command with one byte of state */
struct MenuObj { void* list; void* vt; u16 a, b; };       /* menu: zero-terminated command list */
struct MenuObj8 { void* list; void* vt; };
struct SItem { u8 b[0x28]; };                             /* item slot (fn_80111B34 / fn_80111C24) */
struct SChain { void* next; void* dtor; void* obj; };
struct ItemRef { u8* p; u8 kind; bool flag; };
struct Unit;                                              /* a unit on the map */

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

/* vtables */
extern u8 lbl_80383F28[], lbl_803804E4[], lbl_80380238[], lbl_80380050[];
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

/* virtual functions of the menus (the class tables below) */
void fn_80024E40(void); void fn_80024E4C(void); void fn_80024E58(void); void fn_80024E64(void);
void fn_80024E70(void); void fn_80024E78(void); void fn_80024E80(void); void fn_80024E90(void);
void fn_80024E98(void); void fn_80024EA0(void); void fn_80024EA8(void); void fn_80024EB4(void);
void fn_80024EBC(void); void fn_80024EC4(void); void fn_80024ED4(void); void fn_80024EDC(void);
void fn_8004B2A8(void); void fn_8004B2E0(void); void fn_8004B318(void); void fn_8004B324(void);
void fn_8004B32C(void); void fn_8004B338(void); void fn_8004B3A4(void); void fn_8004B3AC(void);
void fn_8004B418(void); void fn_8004B450(void); void fn_8004B45C(void); void fn_8004B464(void);
void fn_8004B4B0(void); void fn_8004B568(void); void fn_8004B574(void); void fn_8004B57C(void);
void fn_8004B590(void); void fn_8004B5CC(void); void fn_8004B5E0(void); void fn_8004B610(void);
void fn_8004B640(void); void fn_8004B648(void); void fn_8004B688(void); void fn_8004B6D4(void);
void fn_8004B704(void); void fn_8004B70C(void); void fn_8004B73C(void); void fn_8004B744(void);
void fn_8004B74C(void); void fn_8004B77C(void); void fn_8004B784(void); void fn_8004B78C(void);
void fn_8004B7BC(void); void fn_8004B7C4(void); void fn_8004B7CC(void); void fn_8004B7F0(void);
void fn_8004B7F8(void); void fn_8004B800(void);
void fn_80051E84(void); void fn_80051E8C(void); void fn_80051E94(void); void fn_80051E9C(void);
void fn_80051EA4(void); void fn_80051EAC(void); void fn_80051EB4(void); void fn_80051EBC(void);
void fn_80051EC4(void); void fn_80051EC8(void); void fn_80051ED0(void); void fn_80051EDC(void);
void fn_80051EE8(void); void fn_80051EF4(void); void fn_80051EFC(void); void fn_80051F04(void);
void fn_80051F0C(void); void fn_80051F14(void); void fn_80051F4C(void); void fn_80051F84(void);
void fn_80051F8C(void); void fn_80051F94(void); void fn_80051F9C(void); void fn_80051FA4(void);
void fn_80051FAC(void); void fn_80051FB4(void); void fn_80051FBC(void); void fn_80051FC4(void);
void fn_80051FCC(void); void fn_80051FD4(void); void fn_80051FDC(void); void fn_80051FE4(void);
void fn_80068E0C(void); void fn_80068E5C(void); void fn_80068E84(void); void fn_80068EC4(void);
void fn_80069140(void); void fn_80069220(void); void fn_80069428(void); void fn_80069834(void);
void fn_80069838(void); void fn_8006A128(void); void fn_8006A138(void); void fn_8006A7EC(void);
void fn_8006A834(void); void fn_8006A950(void); void fn_8006AA70(void); void fn_8006ABFC(void);
void fn_8006AD0C(void); void fn_8006AD14(void); void fn_8006AD24(void);
void fn_800D4538(void); void fn_800D4570(void); void fn_800D45A8(void); void fn_800D4A10(void);
void fn_800D4CF0(void); void fn_800D4D68(void); void fn_800D4DFC(void);

/* virtual functions of the commands and of the other entries */
void fn_80024DA0(void); void fn_80024DA8(void); void fn_80024DB0(void); void fn_80024DB8(void);
void fn_80024DC0(void); void fn_80024DC8(void); void fn_80024DD0(void); void fn_80024DD8(void);
void fn_80024DE0(void); void fn_80024DF0(void); void fn_80024DFC(void); void fn_80024E0C(void);
void fn_80024E18(void); void fn_80024E20(void);
void fn_8004BE18(void); void fn_8004BE20(void); void fn_8004BEA4(void); void fn_8004BF2C(void);
void fn_8004BF58(void); void fn_8004BF60(void); void fn_8004BF68(void); void fn_8004BFE0(void);
void fn_8004C034(void); void fn_8004C180(void); void fn_8004C1AC(void); void fn_8004C220(void);
void fn_8004C278(void); void fn_8004C2EC(void); void fn_8004C3F4(void); void fn_8004C454(void);
void fn_8004C45C(void); void fn_8004C464(void); void fn_8004C46C(void); void fn_8004C49C(void);
void fn_8004C4A4(void); void fn_8004C4AC(void); void fn_8004C4B4(void); void fn_8004C4BC(void);
void fn_8004C4C4(void); void fn_8004C4F4(void); void fn_8004C4FC(void); void fn_8004C504(void);
void fn_8004C608(void); void fn_8004C610(void); void fn_8004C618(void); void fn_8004C67C(void);
void fn_8004C6D0(void); void fn_8004C780(void); void fn_8004C7F0(void); void fn_8004C7FC(void);
void fn_8004C808(void); void fn_8004C814(void); void fn_8004C820(void); void fn_8004C954(void);
void fn_8004CA34(void); void fn_8004CB40(void); void fn_8004CB98(void); void fn_8004CBA4(void);
void fn_8004CBB0(void); void fn_8004CC98(void); void fn_8004CCFC(void); void fn_8004CD08(void);
void fn_8004CD14(void); void fn_8004CD58(void); void fn_8004CDF4(void); void fn_8004CE00(void);
void fn_8004CE0C(void); void fn_8004CE68(void); void fn_8004CEF4(void); void fn_8004CF18(void);
void fn_8004CFE0(void); void fn_8004D028(void); void fn_8004D040(void); void fn_8004D088(void);
void fn_8004D0AC(void); void fn_8004D1B0(void); void fn_8004D1F4(void); void fn_8004D2CC(void);
void fn_8004D310(void); void fn_8004D35C(void); void fn_8004D554(void); void fn_8004D560(void);
void fn_8004D56C(void); void fn_8004D5B0(void); void fn_8004D5FC(void); void fn_8004D7F0(void);
void fn_8004D7FC(void); void fn_8004D808(void); void fn_8004D838(void); void fn_8004D8C4(void);
void fn_8004D8CC(void); void fn_8004D8D4(void); void fn_8004D8F8(void); void fn_8004D928(void);
void fn_8004D96C(void); void fn_8004D974(void); void fn_8004D97C(void); void fn_8004D988(void);
void fn_8004DA2C(void); void fn_8004DA5C(void); void fn_8004DA68(void); void fn_8004DA74(void);
void fn_8004DB38(void); void fn_8004DB68(void); void fn_8004DB74(void); void fn_8004DB80(void);
void fn_8004DC68(void); void fn_8004DC98(void); void fn_8004DCA4(void); void fn_8004DCB0(void);
void fn_8004DD30(void); void fn_8004DD60(void); void fn_8004DD6C(void); void fn_8004DD78(void);
void fn_8004DE28(void); void fn_8004DE30(void); void fn_8004DE38(void); void fn_8004DE40(void);
void fn_8004DE70(void); void fn_8004E060(void); void fn_8004E068(void); void fn_8004E070(void);
void fn_8004E0A0(void); void fn_8004E290(void); void fn_8004E298(void); void fn_8004E2A0(void);
void fn_8004E478(void); void fn_8004E4A8(void); void fn_8004E4F8(void); void fn_8004E500(void);
void fn_8004E508(void); void fn_8004E514(void); void fn_8004E544(void); void fn_8004E724(void);
void fn_8004E730(void); void fn_8004E73C(void); void fn_8004E790(void); void fn_8004E79C(void);
void fn_8004E94C(void); void fn_8004E958(void); void fn_8004E988(void); void fn_8004EB74(void);
void fn_8004EB7C(void); void fn_8004EB88(void); void fn_8004EB90(void); void fn_8004EBC0(void);
void fn_8004EDB8(void); void fn_8004EDC0(void); void fn_8004EDCC(void); void fn_8004EDD4(void);
void fn_8004EE04(void); void fn_8004EFF8(void); void fn_8004F004(void); void fn_8004F00C(void);
void fn_8004F014(void); void fn_8004F01C(void); void fn_8004F04C(void); void fn_8004F238(void);
void fn_8004F244(void); void fn_8004F250(void); void fn_8004F258(void); void fn_8004F264(void);
void fn_8004F294(void); void fn_8004F46C(void); void fn_8004F4C0(void); void fn_8004F514(void);
void fn_8004F51C(void); void fn_8004F528(void); void fn_8004F558(void); void fn_8004F750(void);
void fn_8004F75C(void); void fn_8004F768(void); void fn_8004F770(void); void fn_8004F77C(void);
void fn_8004F7AC(void); void fn_8004F990(void); void fn_8004F998(void); void fn_8004F9A4(void);
void fn_8004F9AC(void); void fn_8004F9B8(void); void fn_8004F9E8(void); void fn_8004FBCC(void);
void fn_8004FBD4(void); void fn_8004FBE0(void); void fn_8004FBEC(void); void fn_8004FC10(void);
void fn_8004FD00(void); void fn_8004FDF8(void); void fn_8004FECC(void); void fn_8004FED4(void);
void fn_8004FEDC(void); void fn_8004FF00(void); void fn_8004FF30(void); void fn_8004FFB0(void);
void fn_8004FFE0(void); void fn_8004FFEC(void); void fn_8004FFF8(void); void fn_80050248(void);
void fn_80050464(void); void fn_80050494(void); void fn_800504A0(void); void fn_800504AC(void);
void fn_800506FC(void); void fn_8005072C(void); void fn_80050738(void); void fn_80050744(void);
void fn_80050994(void); void fn_800509C4(void); void fn_800509D0(void); void fn_800509DC(void);
void fn_80050AC4(void); void fn_80050AF4(void); void fn_80050B4C(void); void fn_80050BA4(void);
void fn_80050BD4(void); void fn_80050BE0(void); void fn_80050BEC(void); void fn_80050C1C(void);
void fn_80050DD0(void); void fn_80050DD8(void); void fn_80050DE4(void); void fn_80050E94(void);
void fn_80050F3C(void); void fn_80050F48(void); void fn_80050F54(void); void fn_80051000(void);
void fn_80051094(void); void fn_800510A0(void); void fn_800510AC(void); void fn_80051110(void);
void fn_80051168(void); void fn_80051174(void); void fn_80051180(void); void fn_800511E4(void);
void fn_800512C0(void); void fn_800512CC(void); void fn_800512D8(void); void fn_80051408(void);
void fn_80051410(void); void fn_80051418(void); void fn_80051428(void); void fn_80051540(void);
void fn_80051550(void); void fn_80051558(void); void fn_80051560(void); void fn_80051568(void);
void fn_80051574(void); void fn_8005157C(void); void fn_80051588(void); void fn_800515B8(void);
void fn_80051780(void); void fn_8005178C(void); void fn_80051798(void); void fn_800517E8(void);
void fn_800519B0(void); void fn_800519BC(void); void fn_800519C4(void); void fn_80051A14(void);
void fn_80051BDC(void); void fn_80051BE8(void); void fn_80051BF0(void); void fn_80051C40(void);
void fn_80051E24(void); void fn_80051E30(void); void fn_80051E3C(void); void fn_80051E6C(void);
void fn_80051E78(void);
void fn_80051FEC(void);
void fn_80069984(void); void fn_800699DC(void); void fn_80069B0C(void); void fn_8006A144(void);
void fn_8006A19C(void); void fn_8006A210(void); void fn_8006A648(void); void fn_8006A6D8(void);
void fn_8006A70C(void); void fn_8006A7C8(void); void fn_8006AF38(void);
void fn_800D5684(void); void fn_800D568C(void);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void *lbl_8037B268[], *lbl_8037B2FC[], *lbl_8037B348[], *lbl_8037B428[], *lbl_8037B490[];
extern MenuObj lbl_803CAA20, lbl_803CAA2C, lbl_803CAA38, lbl_803CAA44, lbl_803CAA50, lbl_803CAA5C, lbl_803CAA68;
extern MenuObj lbl_803CAA74, lbl_803CAA80, lbl_803CAA8C, lbl_803CAA98, lbl_803CAAA4, lbl_803CAAB0, lbl_803CAABC;
extern MenuObj lbl_803CAAC8, lbl_803CAB08, lbl_803CAB14, lbl_803CAB20, lbl_803CAB2C;
extern SItem lbl_803CAAE0;
extern void* lbl_804CA0C8[];
extern const char lbl_80361B28[];
extern MenuVt lbl_8037B4CC, lbl_8037B5FC, lbl_8037B72C, lbl_8037B7C0, lbl_8037B8F0, lbl_8037B984, lbl_8037BBEC;
extern MenuVt lbl_8037BC80, lbl_8037BD14;
extern MenuVt9C lbl_8037B560, lbl_8037B690, lbl_8037B854, lbl_8037BA18, lbl_8037BAB4, lbl_8037BB50;
extern MenuItemVt60 lbl_8037BDA8;
extern MenuItemVt lbl_8037BE08, lbl_8037BE60, lbl_8037BEB8, lbl_8037BF10, lbl_8037BF68, lbl_8037BFC0, lbl_8037C018;
extern MenuItemVt lbl_8037C070, lbl_8037C0C8, lbl_8037C120, lbl_8037C178, lbl_8037C1D0, lbl_8037C228, lbl_8037C280;
extern MenuItemVt lbl_8037C2D8, lbl_8037C330, lbl_8037C388, lbl_8037C3E0, lbl_8037C438, lbl_8037C490, lbl_8037C4E8;
extern MenuItemVt lbl_8037C540, lbl_8037C598, lbl_8037C5F0, lbl_8037C648, lbl_8037C6A0, lbl_8037C6F8, lbl_8037C750;
extern MenuItemVt lbl_8037C7A8, lbl_8037C800, lbl_8037C858, lbl_8037C8B0, lbl_8037C908, lbl_8037C960, lbl_8037C9B8;
extern MenuItemVt lbl_8037CA10, lbl_8037CA68, lbl_8037CAC0, lbl_8037CB18, lbl_8037CB70, lbl_8037CBC8, lbl_8037CC20;
extern MenuItemVt lbl_8037CC78, lbl_8037CCD0, lbl_8037CD28, lbl_8037CD80, lbl_8037CDD8, lbl_8037CE30, lbl_8037CE88;
extern MenuItemVt lbl_8037CEE0, lbl_8037CF38, lbl_8037CF90, lbl_8037D0B0, lbl_8037D108, lbl_8037D160, lbl_8037D1B8;
extern MenuItemVt lbl_8037D210;
extern MenuItemVt64 lbl_8037CFE8, lbl_8037D04C;
#else

/* .rodata 0x80361B28: name of the process of script lbl_8037B490 */
extern const char lbl_80361B28[] = "E_DropSkill";

/* .sbss 0x804CB2D8-0x804CB3F8, in address order: the menu commands, the menu lbl_804CB3B0, and the unit and the
   skill that the menus of a new item or skill work on */
CmdObj lbl_804CB2D8, lbl_804CB2DC, lbl_804CB2E0, lbl_804CB2E4, lbl_804CB2E8, lbl_804CB2EC, lbl_804CB2F0;
CmdObj8 lbl_804CB2F8;
CmdObj lbl_804CB300, lbl_804CB304, lbl_804CB308, lbl_804CB30C, lbl_804CB310, lbl_804CB314, lbl_804CB318;
CmdObj lbl_804CB31C, lbl_804CB320, lbl_804CB324, lbl_804CB328, lbl_804CB32C, lbl_804CB330, lbl_804CB334;
CmdObj lbl_804CB338, lbl_804CB33C, lbl_804CB340, lbl_804CB344, lbl_804CB348;
CmdObj8 lbl_804CB350;
CmdObj lbl_804CB358, lbl_804CB35C, lbl_804CB360, lbl_804CB364, lbl_804CB368, lbl_804CB36C, lbl_804CB370;
CmdObj lbl_804CB374, lbl_804CB378, lbl_804CB37C, lbl_804CB380, lbl_804CB384, lbl_804CB388, lbl_804CB38C;
CmdObj lbl_804CB390, lbl_804CB394, lbl_804CB398, lbl_804CB39C, lbl_804CB3A0, lbl_804CB3A4, lbl_804CB3A8;
CmdObj lbl_804CB3AC;
MenuObj8 lbl_804CB3B0;
CmdObj lbl_804CB3B8, lbl_804CB3BC, lbl_804CB3C0, lbl_804CB3C4, lbl_804CB3C8, lbl_804CB3CC, lbl_804CB3D0;
CmdObj lbl_804CB3D4;
Unit* lbl_804CB3D8; /* unit that gets the new item lbl_803CAAE0 (set by fn_8004AD18) */
CmdObj lbl_804CB3DC;
Unit* lbl_804CB3E0; /* unit that gets the new skill lbl_804CB3E8 (set by fn_8004B03C) */
ItemRef lbl_804CB3E8;
CmdObj lbl_804CB3F0;

/* .sdata 0x804CA0C8: the ballista's weapon, list of menu lbl_803CAA44 */
void* lbl_804CA0C8[] = {
    &lbl_804CB394, 0,
};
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
    (void*)0x2003, (void*)lbl_80361B28, (void*)0x100A, (void*)0x200F, (void*)fn_8004AEF0, (void*)0x100A,
    (void*)0xA1001, (void*)0x200F, (void*)fn_8004AF00, (void*)0x100A, (void*)0x200F, (void*)fn_8004AF14,
    (void*)0x200F, (void*)fn_8004AFB8, 0,
};
#endif

/* .data 0x8037B4CC-0x8037D268: the class tables, one per class of the menus and commands constructed below. All
   their virtual functions are inline, so the tables are weak: the original reaches each one by name. A row holds
   0x20 bytes, so the rows start at slots 00 (two zero words, then v08), v20, v40, v60 and v80 (see menu_vt.h).
   The message ids are what the text functions return (v0C and v10 of a command, v08 and v94 of a question).
   The menus lbl_803CAA38, lbl_803CAA50, lbl_803CAA5C and lbl_804CB3B0 have the tables of their base classes. */
#if !TARGET_PC
/* lbl_803CAB2C: the skills of lbl_804CB3E0, to choose the one to drop; caption MC_DS1..3 */
__declspec(weak) MenuVt lbl_8037B4CC = {
    0, 0, fn_80024EA8, fn_80024EA0, fn_8004B2A8, fn_8004B318, fn_80051EC4, fn_80068E5C,
    fn_8004B2E0, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_800D4A10, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051EBC, fn_80051EB4, fn_80051EAC, fn_80024E78, fn_80024EC4, fn_80051EA4,
    fn_80051E9C, fn_80051E94, fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80051E8C, fn_80051E84, fn_80024E64,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* lbl_803CAB20: question MNT_PRES (with the skill's name), MNT_POSTDSKL */
__declspec(weak) MenuVt9C lbl_8037B560 = {
    {
        0, 0, fn_8004B338, fn_80024EA0, fn_8006AD24, fn_80068E0C, fn_8006A7EC, fn_8006A834,
        fn_8004B324, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
        fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051F84, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
        fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
        fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
    },
    fn_8004B32C, fn_8004B3A4,
};
/* lbl_803CAB14: the items of lbl_804CB3D8 and the new one, to choose the one to give up; caption MC_W1..3
   (with a convoy) or MC_D1..3 */
__declspec(weak) MenuVt lbl_8037B5FC = {
    0, 0, fn_80024EA8, fn_80024EA0, fn_8004B3AC, fn_8004B450, fn_8006A138, fn_80068E5C,
    fn_8004B418, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_800D4A10, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051FB4, fn_80051FAC, fn_80051FA4, fn_80024E78, fn_80024EC4, fn_80051F9C,
    fn_80051F94, fn_80051F8C, fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80051E8C, fn_80051E84, fn_80024E64,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* lbl_803CAB08: question MNT_PREI (with the item's name), MNT_POSTSEND (with a convoy) or MNT_POSTDROP */
__declspec(weak) MenuVt9C lbl_8037B690 = {
    {
        0, 0, fn_8004B4B0, fn_80024EA0, fn_8006AD24, fn_80068E0C, fn_8006A7EC, fn_8006A834,
        fn_8004B45C, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
        fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051F84, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
        fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
        fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
    },
    fn_8004B464, fn_80051FBC,
};
/* lbl_803CAAC8: the items of the target of the Hammerne staff, to choose the one to repair */
__declspec(weak) MenuVt lbl_8037B72C = {
    0, 0, fn_80024EA8, fn_80024EA0, fn_8004B574, fn_8004B57C, fn_8006A138, fn_80068E5C,
    fn_800D4538, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_800D4A10, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051FB4, fn_80051FAC, fn_80051FA4, fn_80024E78, fn_80024EC4, fn_80051F9C,
    fn_80051F94, fn_80051F8C, fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80051E8C, fn_80051E84, fn_8004B568,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* lbl_803CAABC: the items of the target of the command MMM_STEAL; caption MC_S1..3 */
__declspec(weak) MenuVt lbl_8037B7C0 = {
    0, 0, fn_80024EA8, fn_80024EA0, fn_8004B590, fn_8004B5CC, fn_8006A138, fn_80068E5C,
    fn_800D4538, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_800D4A10, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051FB4, fn_80051FAC, fn_80051FA4, fn_80024E78, fn_80024EC4, fn_80051F9C,
    fn_80051F94, fn_80051F8C, fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80051E8C, fn_80051E84, fn_80024E64,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* lbl_803CAAB0: question MD_ST1, MD_ST2 (opened by fn_8004AB04) */
__declspec(weak) MenuVt9C lbl_8037B854 = {
    {
        0, 0, fn_8004B648, fn_80024EA0, fn_8006AD24, fn_8004B610, fn_8006A7EC, fn_8006A834,
        fn_8004B5E0, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
        fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051F84, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
        fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
        fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
    },
    fn_8004B640, fn_80051FBC,
};
/* lbl_803CAAA4: question MD_INTR or MD_INTR_N (opened by fn_8004AAF0) */
__declspec(weak) MenuVt lbl_8037B8F0 = {
    0, 0, fn_8004B688, fn_80024EA0, fn_8006A950, fn_80068E0C, fn_8006A7EC, fn_8006A834,
    fn_8006AD14, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051FC4, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
    fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* lbl_803CAA98: question MD_RA of the command MMM_ZOEN */
__declspec(weak) MenuVt lbl_8037B984 = {
    0, 0, fn_8004B704, fn_80024EA0, fn_8006A950, fn_80068E0C, fn_8006A7EC, fn_8006A834,
    fn_8004B6D4, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051FC4, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
    fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* lbl_803CAA8C: question MD_EA, MD_EA2 of the command MMM_ESC */
__declspec(weak) MenuVt9C lbl_8037BA18 = {
    {
        0, 0, fn_8004B744, fn_80024EA0, fn_8006AD24, fn_80068E0C, fn_8006A7EC, fn_8006A834,
        fn_8004B70C, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
        fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051F84, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
        fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
        fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
    },
    fn_8004B73C, fn_80051FBC,
};
/* lbl_803CAA80: question MD_AA, MD_A2 of the command MMM_ARR */
__declspec(weak) MenuVt9C lbl_8037BAB4 = {
    {
        0, 0, fn_8004B784, fn_80024EA0, fn_8006AD24, fn_80068E0C, fn_8006A7EC, fn_8006A834,
        fn_8004B74C, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
        fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051F84, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
        fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
        fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
    },
    fn_8004B77C, fn_80051FBC,
};
/* lbl_803CAA74: question MD_CA, MD_A2 of the command MMM_CONQ */
__declspec(weak) MenuVt9C lbl_8037BB50 = {
    {
        0, 0, fn_8004B7C4, fn_80024EA0, fn_8006AD24, fn_80068E0C, fn_8006A7EC, fn_8006A834,
        fn_8004B78C, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
        fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051F84, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
        fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
        fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
    },
    fn_8004B7BC, fn_80051FBC,
};
/* lbl_803CAA68: question MD_DA of the item command MMM_IDROP */
__declspec(weak) MenuVt lbl_8037BBEC = {
    0, 0, fn_8004B7F0, fn_80024EA0, fn_8006A950, fn_80068E0C, fn_8006A7EC, fn_8006A834,
    fn_8004B7CC, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051FC4, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
    fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* lbl_803CAA44: the ballista's weapon, for the command MMM_SH */
__declspec(weak) MenuVt lbl_8037BC80 = {
    0, 0, fn_80024EA8, fn_80024EA0, fn_8004B7F8, fn_8006A128, fn_8006A138, fn_80068E5C,
    fn_800D4538, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_800D4A10, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051FB4, fn_80051FAC, fn_80051FA4, fn_80024E78, fn_80024EC4, fn_80051F9C,
    fn_80051F94, fn_80051F8C, fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80051E8C, fn_80051E84, fn_80024E64,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* lbl_803CAA20: the commands of a unit; lbl_803CAA2C: only MMM_ORDER and MMM_DEMAND (fn_8004A870 picks one of the
   two menus by bit 0 of the unit's flags) */
__declspec(weak) MenuVt lbl_8037BD14 = {
    0, 0, fn_80024EA8, fn_80024EA0, fn_80069838, fn_80068E0C, fn_80068E84, fn_80069220,
    fn_8004B800, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_80069428, fn_80069834, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80024EDC, fn_80051FDC, fn_80024ED4, fn_80024E78, fn_80051FE4, fn_80051EC8,
    fn_80051FD4, fn_80051FCC, fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80051E8C, fn_80051E84, fn_80024E64,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};

/* lbl_804CB3F0: a skill of the list lbl_803CAB2C. It adds two functions: skill number i of a unit, skill of an entry */
__declspec(weak) MenuItemVt60 lbl_8037BDA8 = {
    {
        0, 0, fn_80024E18, fn_80024E0C, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_8006A6D8,
        fn_80024DD8, fn_800D5684, fn_8004BEA4, fn_8006A648, fn_8004BE20, fn_80024DD0, fn_80024DC8, fn_80024DC0,
        fn_80024DB8, fn_8004BE18, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
    },
    fn_8006A70C, fn_8006A7C8,
};
/* lbl_804CB3DC: an item of the list lbl_803CAB14; the last entry is the new item */
__declspec(weak) MenuItemVt lbl_8037BE08 = {
    0, 0, fn_80024E18, fn_80024E0C, fn_8004BF58, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8004C034, fn_8004BF68, fn_8004BFE0, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8004BF60, fn_80024DA8, fn_8004BF2C, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3D4: an item of the Hammerne list lbl_803CAAC8 */
__declspec(weak) MenuItemVt lbl_8037BE60 = {
    0, 0, fn_80024E18, fn_80024E0C, fn_80051FEC, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8004C220, fn_8004C1AC, fn_8004C180, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8006A144, fn_80024DA8, fn_8006A210, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3D0: an item of the steal list lbl_803CAABC; MW_ST1..4 tell why it cannot be stolen */
__declspec(weak) MenuItemVt lbl_8037BEB8 = {
    0, 0, fn_80024E18, fn_80024E0C, fn_80051FEC, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8004C3F4, fn_8004C278, fn_8004C2EC, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8006A144, fn_80024DA8, fn_8006A210, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3CC: M_ASK_N, back to the list of items or skills */
__declspec(weak) MenuItemVt lbl_8037BF10 = {
    0, 0, fn_80024E18, fn_8004C464, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8004C45C, fn_8006AF38, fn_8004C454, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3C8: M_ASK_N, gives up the command */
__declspec(weak) MenuItemVt lbl_8037BF68 = {
    0, 0, fn_80024E18, fn_8004C4A4, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8004C49C, fn_8006AF38, fn_8004C46C, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3C4: M_ASK_Y */
__declspec(weak) MenuItemVt lbl_8037BFC0 = {
    0, 0, fn_80024E18, fn_8004C4BC, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8004C4B4, fn_8006AF38, fn_8004C4AC, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3C0: M_ASK_N, keeps the item of MMM_IDROP */
__declspec(weak) MenuItemVt lbl_8037C018 = {
    0, 0, fn_80024E18, fn_8004C4FC, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8004C4F4, fn_8006AF38, fn_8004C4C4, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3BC: M_ASK_Y, drops the item of MMM_IDROP */
__declspec(weak) MenuItemVt lbl_8037C070 = {
    0, 0, fn_80024E18, fn_8004C610, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8004C608, fn_8006AF38, fn_8004C504, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3B8: an item of the list lbl_803CAA5C (MMM_ITEM); opens the menu lbl_804CB3B0 of the next five commands */
__declspec(weak) MenuItemVt lbl_8037C0C8 = {
    0, 0, fn_80024E18, fn_80024E0C, fn_80051FEC, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8004C67C, fn_8006A19C, fn_8004C618, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8006A144, fn_80024DA8, fn_8006A210, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3AC: item command MMM_IDROP, drop */
__declspec(weak) MenuItemVt lbl_8037C120 = {
    0, 0, fn_80024E18, fn_8004C7FC, fn_8004C7F0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004C780, fn_800D568C, fn_800699DC, fn_8004C6D0, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3A8: item command MMM_ITRADE, trade */
__declspec(weak) MenuItemVt lbl_8037C178 = {
    0, 0, fn_80024E18, fn_8004C814, fn_8004C808, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004C954, fn_800D568C, fn_800699DC, fn_8004C820, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3A4: item command MMM_IDEQUIP, unequip */
__declspec(weak) MenuItemVt lbl_8037C1D0 = {
    0, 0, fn_80024E18, fn_8004CBA4, fn_8004CB98, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004CB40, fn_800D568C, fn_800699DC, fn_8004CA34, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB3A0: item command MMM_IEQUIP, equip */
__declspec(weak) MenuItemVt lbl_8037C228 = {
    0, 0, fn_80024E18, fn_8004CD08, fn_8004CCFC, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004CC98, fn_800D568C, fn_800699DC, fn_8004CBB0, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB39C: item command MMM_IUSE, use */
__declspec(weak) MenuItemVt lbl_8037C280 = {
    0, 0, fn_80024E18, fn_8004CE00, fn_8004CDF4, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004CD58, fn_800D568C, fn_800699DC, fn_8004CD14, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB398: a staff of the list lbl_803CAA50 (MMM_ROD) */
__declspec(weak) MenuItemVt lbl_8037C2D8 = {
    0, 0, fn_80024E18, fn_80024E0C, fn_80051FEC, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8004CE68, fn_8006A19C, fn_8004CE0C, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8006A144, fn_80024DA8, fn_8006A210, fn_80069B0C, fn_80069984,
};
/* lbl_804CB394: the weapon of the ballista the unit stands on (MMM_SH); under the cursor it shows its range */
__declspec(weak) MenuItemVt lbl_8037C330 = {
    0, 0, fn_80024E18, fn_80024E0C, fn_80051FEC, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004D040, fn_800D568C, fn_8006A19C, fn_8004D028, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8004CF18, fn_8004CEF4, fn_8004CFE0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB390: a weapon of the list lbl_803CAA38 (MMM_ATTACK); under the cursor it shows its range */
__declspec(weak) MenuItemVt lbl_8037C388 = {
    0, 0, fn_80024E18, fn_80024E0C, fn_80051FEC, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8004D1F4, fn_8006A19C, fn_8004D1B0, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8004D0AC, fn_8004D088, fn_8006A210, fn_80069B0C, fn_80069984,
};

/* The commands of a unit. Four message ids are "M" and a Japanese word in Shift-JIS, written in Latin letters here.
   Six commands are in no list: MMM_CATCH, MMM_ZOEN, MMM_FLUTTER, "M" houkou, "M" ten and "M" chi. */
/* lbl_804CB368: MMM_DEMAND, for a unit with SID_HERO; text in a colour of its own */
__declspec(weak) MenuItemVt lbl_8037C3E0 = {
    0, 0, fn_80024E18, fn_8004D560, fn_8004D554, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004D35C, fn_800D568C, fn_800699DC, fn_8004D2CC, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_8004D310,
};
/* lbl_804CB364: MMM_ORDER, for a unit with SID_HERO; text in a colour of its own */
__declspec(weak) MenuItemVt lbl_8037C438 = {
    0, 0, fn_80024E18, fn_8004D7FC, fn_8004D7F0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004D5FC, fn_800D568C, fn_800699DC, fn_8004D56C, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_8004D5B0,
};
/* lbl_804CB38C: "M" rakuseki (falling rocks), where the map has an object of kind 10 */
__declspec(weak) MenuItemVt lbl_8037C490 = {
    0, 0, fn_80024E18, fn_8004D8CC, fn_8004D8C4, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004D838, fn_800D568C, fn_800699DC, fn_8004D808, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB388: MMM_FLUTTER; its usability is always 3 (hidden) */
__declspec(weak) MenuItemVt lbl_8037C4E8 = {
    0, 0, fn_80024E18, fn_8004D97C, fn_8004D974, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004D96C, fn_800D568C, fn_800699DC, fn_8004D928, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8004D8F8, fn_8004D8D4, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB384: MMM_DEMETAMOR, a unit with SID_LYCANTHROPE changes back */
__declspec(weak) MenuItemVt lbl_8037C540 = {
    0, 0, fn_80024E18, fn_8004DA68, fn_8004DA5C, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004D988, fn_800D568C, fn_800699DC, fn_8004DA2C, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB380: MMM_HMETAMOR, transform with SID_HALFBEAST */
__declspec(weak) MenuItemVt lbl_8037C598 = {
    0, 0, fn_80024E18, fn_8004DB74, fn_8004DB68, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004DA74, fn_800D568C, fn_800699DC, fn_8004DB38, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB37C: MMM_METAMOR, transform with a full gauge (30) */
__declspec(weak) MenuItemVt lbl_8037C5F0 = {
    0, 0, fn_80024E18, fn_8004DCA4, fn_8004DC98, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004DB80, fn_800D568C, fn_800699DC, fn_8004DC68, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB318: MMM_HEALHAND */
__declspec(weak) MenuItemVt lbl_8037C648 = {
    0, 0, fn_80024E18, fn_8004DD6C, fn_8004DD60, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004DCB0, fn_800D568C, fn_800699DC, fn_8004DD30, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB378: "M" houkou (howl); its usability is always 3 (hidden) */
__declspec(weak) MenuItemVt lbl_8037C6A0 = {
    0, 0, fn_80024E18, fn_8004DE38, fn_8004DE30, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004DE28, fn_800D568C, fn_800699DC, fn_8004DD78, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB374: "M" ten (sky) */
__declspec(weak) MenuItemVt lbl_8037C6F8 = {
    0, 0, fn_80024E18, fn_8004E068, fn_8004E060, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004DE70, fn_800D568C, fn_800699DC, fn_8004DE40, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB370: "M" chi (earth) */
__declspec(weak) MenuItemVt lbl_8037C750 = {
    0, 0, fn_80024E18, fn_8004E298, fn_8004E290, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004E0A0, fn_800D568C, fn_800699DC, fn_8004E070, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB36C: MMM_ITRADE, trade items with another unit */
__declspec(weak) MenuItemVt lbl_8037C7A8 = {
    0, 0, fn_80024E18, fn_8004C814, fn_8004C808, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004E2A0, fn_800D568C, fn_800699DC, fn_8004E478, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB360: MMM_ZOEN (reinforcements); its usability is always 3 (hidden) */
__declspec(weak) MenuItemVt lbl_8037C800 = {
    0, 0, fn_80024E18, fn_8004E508, fn_8004E500, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004E4F8, fn_800D568C, fn_800699DC, fn_8004E4A8, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB314: MMM_STEAL */
__declspec(weak) MenuItemVt lbl_8037C858 = {
    0, 0, fn_80024E18, fn_8004E730, fn_8004E724, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004E544, fn_800D568C, fn_800699DC, fn_8004E514, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB31C: MMM_GALDR, opens a menu of its own (fn_8023FC40) */
__declspec(weak) MenuItemVt lbl_8037C8B0 = {
    0, 0, fn_80024E18, fn_8004E790, fn_8004E94C, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004E79C, fn_800D568C, fn_800699DC, fn_8004E73C, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB33C: MMM_CRECV, take the unit another one carries */
__declspec(weak) MenuItemVt lbl_8037C908 = {
    0, 0, fn_80024E18, fn_8004EB7C, fn_8004EB74, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_8004EB88, fn_8004E988, fn_800D568C, fn_800699DC, fn_8004E958, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB338: MMM_CSEND, give the carried unit to another one */
__declspec(weak) MenuItemVt lbl_8037C960 = {
    0, 0, fn_80024E18, fn_8004EDC0, fn_8004EDB8, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_8004EDCC, fn_8004EBC0, fn_800D568C, fn_800699DC, fn_8004EB90, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB334: MMM_ROD, use a staff */
__declspec(weak) MenuItemVt lbl_8037C9B8 = {
    0, 0, fn_8004F014, fn_8004F004, fn_8004EFF8, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_8004F00C, fn_8004EE04, fn_800D568C, fn_800699DC, fn_8004EDD4, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB330: MMM_DROPOFF, put down the carried unit */
__declspec(weak) MenuItemVt lbl_8037CA10 = {
    0, 0, fn_8004F258, fn_8004F244, fn_8004F238, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_8004F250, fn_8004F04C, fn_800D568C, fn_800699DC, fn_8004F01C, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB32C: MMM_RESCUE, carry another unit */
__declspec(weak) MenuItemVt lbl_8037CA68 = {
    0, 0, fn_8004F51C, fn_8004F4C0, fn_8004F46C, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_8004F514, fn_8004F294, fn_800D568C, fn_800699DC, fn_8004F264, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB328: MMM_CATCH */
__declspec(weak) MenuItemVt lbl_8037CAC0 = {
    0, 0, fn_8004F770, fn_8004F75C, fn_8004F750, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_8004F768, fn_8004F558, fn_800D568C, fn_800699DC, fn_8004F528, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB324: MMM_TACKLE2 */
__declspec(weak) MenuItemVt lbl_8037CB18 = {
    0, 0, fn_8004F9AC, fn_8004F998, fn_8004F990, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_8004F9A4, fn_8004F7AC, fn_800D568C, fn_800699DC, fn_8004F77C, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB320: MMM_TACKLE1 */
__declspec(weak) MenuItemVt lbl_8037CB70 = {
    0, 0, fn_8004FBE0, fn_8004FBD4, fn_8004FBCC, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004F9E8, fn_800D568C, fn_800699DC, fn_8004F9B8, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB310: MMM_SH, shoot with the ballista the unit stands on; under the cursor it shows its range */
__declspec(weak) MenuItemVt lbl_8037CBC8 = {
    0, 0, fn_80024E18, fn_8004FED4, fn_8004FECC, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004FDF8, fn_800D568C, fn_800699DC, fn_8004FD00, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8004FC10, fn_8004FBEC, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* Under the cursor, the next six show the range of the unit's weapons */
/* lbl_804CB30C: MMM_EVILEYE */
__declspec(weak) MenuItemVt lbl_8037CC20 = {
    0, 0, fn_80024E18, fn_8004FFEC, fn_8004FFE0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004FF30, fn_800D568C, fn_800699DC, fn_8004FFB0, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8004FF00, fn_8004FEDC, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB308: MMM_WARMUP */
__declspec(weak) MenuItemVt lbl_8037CC78 = {
    0, 0, fn_80024E18, fn_800504A0, fn_80050494, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_8004FFF8, fn_800D568C, fn_800699DC, fn_80050464, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8004FF00, fn_8004FEDC, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB304: MMM_FAIRNESS */
__declspec(weak) MenuItemVt lbl_8037CCD0 = {
    0, 0, fn_80024E18, fn_80050738, fn_8005072C, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800504AC, fn_800D568C, fn_800699DC, fn_800506FC, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8004FF00, fn_8004FEDC, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB300: MMM_GAMBLE */
__declspec(weak) MenuItemVt lbl_8037CD28 = {
    0, 0, fn_80024E18, fn_800509D0, fn_800509C4, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_80050744, fn_800D568C, fn_800699DC, fn_80050994, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8004FF00, fn_8004FEDC, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB2F8: MMM_FRAGT, MMM_FRAGS, MMM_FRAGD or MMM_FRAGW, after the kind of the target (kept at +4) */
__declspec(weak) MenuItemVt lbl_8037CD80 = {
    0, 0, fn_80024E18, fn_80050B4C, fn_80050AF4, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800509DC, fn_800D568C, fn_800699DC, fn_80050AC4, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8004FF00, fn_8004FEDC, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB2F0: MMM_ATTACK */
__declspec(weak) MenuItemVt lbl_8037CDD8 = {
    0, 0, fn_80024E18, fn_80050BE0, fn_80050BD4, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_80050248, fn_800D568C, fn_800699DC, fn_80050BA4, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8004FF00, fn_8004FEDC, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB2EC: MMM_ITEM */
__declspec(weak) MenuItemVt lbl_8037CE30 = {
    0, 0, fn_80024E18, fn_80050DD8, fn_80050DD0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_80050C1C, fn_800D568C, fn_800699DC, fn_80050BEC, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB2E8: MMM_GREET */
__declspec(weak) MenuItemVt lbl_8037CE88 = {
    0, 0, fn_80024E18, fn_80050F48, fn_80050F3C, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_80050E94, fn_800D568C, fn_800699DC, fn_80050DE4, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB2E4: MMM_TALK */
__declspec(weak) MenuItemVt lbl_8037CEE0 = {
    0, 0, fn_80024E18, fn_800510A0, fn_80051094, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_80051000, fn_800D568C, fn_800699DC, fn_80050F54, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB358: MMM_EXTINCTION */
__declspec(weak) MenuItemVt lbl_8037CF38 = {
    0, 0, fn_80024E18, fn_80051174, fn_80051168, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_80051110, fn_800D568C, fn_800699DC, fn_800510AC, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB350: MMM_TORCH; it keeps the kind of its target at +4 */
__declspec(weak) MenuItemVt lbl_8037CF90 = {
    0, 0, fn_80024E18, fn_800512CC, fn_800512C0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800511E4, fn_800D568C, fn_800699DC, fn_80051180, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB348: MMM_DOOR. This class and the next add three functions: message of the greyed command (MW_DOOR,
   MW_TBOX), action number, bit of what the command opens */
__declspec(weak) MenuItemVt64 lbl_8037CFE8 = {
    {
        0, 0, fn_80024E18, fn_80051568, fn_80051560, fn_80024E20, fn_80024DFC, fn_80024DE0,
        fn_80024DD8, fn_80051428, fn_800D568C, fn_800699DC, fn_800512D8, fn_80024DD0, fn_80024DC8, fn_80024DC0,
        fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
    },
    fn_80051558, fn_80051550, fn_80051540,
};
/* lbl_804CB344: MMM_TBOX, open a chest */
__declspec(weak) MenuItemVt64 lbl_8037D04C = {
    {
        0, 0, fn_80024E18, fn_8005157C, fn_80051574, fn_80024E20, fn_80024DFC, fn_80024DE0,
        fn_80024DD8, fn_80051428, fn_800D568C, fn_800699DC, fn_800512D8, fn_80024DD0, fn_80024DC8, fn_80024DC0,
        fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
    },
    fn_80051408, fn_80051410, fn_80051418,
};
/* lbl_804CB340: MMM_VISIT */
__declspec(weak) MenuItemVt lbl_8037D0B0 = {
    0, 0, fn_80024E18, fn_8005178C, fn_80051780, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800515B8, fn_800D568C, fn_800699DC, fn_80051588, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB35C: MMM_ESC, escape from the map */
__declspec(weak) MenuItemVt lbl_8037D108 = {
    0, 0, fn_80024E18, fn_800519BC, fn_800519B0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800517E8, fn_800D568C, fn_800699DC, fn_80051798, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB2E0: MMM_ARR, arrive */
__declspec(weak) MenuItemVt lbl_8037D160 = {
    0, 0, fn_80024E18, fn_80051BE8, fn_80051BDC, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_80051A14, fn_800D568C, fn_800699DC, fn_800519C4, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB2DC: MMM_CONQ, seize */
__declspec(weak) MenuItemVt lbl_8037D1B8 = {
    0, 0, fn_80024E18, fn_80051E30, fn_80051E24, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_80051C40, fn_800D568C, fn_800699DC, fn_80051BF0, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* lbl_804CB2D8: MMM_TAIKI, wait */
__declspec(weak) MenuItemVt lbl_8037D210 = {
    0, 0, fn_80024E18, fn_80051E78, fn_80051E6C, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_800D568C, fn_800699DC, fn_80051E3C, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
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
static inline void CtorMenuList(MenuObj* o, void* l) { CtorMenuP(o, l); o->vt = &lbl_8037BD14; }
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
    lbl_804CB2D8.vt = &lbl_8037D210;
    CtorCmd(&lbl_804CB2DC);
    lbl_804CB2DC.vt = &lbl_8037D1B8;
    CtorCmd(&lbl_804CB2E0);
    lbl_804CB2E0.vt = &lbl_8037D160;
    CtorCmd(&lbl_804CB2E4);
    lbl_804CB2E4.vt = &lbl_8037CEE0;
    CtorCmd(&lbl_804CB2E8);
    lbl_804CB2E8.vt = &lbl_8037CE88;
    CtorCmd(&lbl_804CB2EC);
    lbl_804CB2EC.vt = &lbl_8037CE30;
    CtorCmdX(&lbl_804CB2F0);
    lbl_804CB2F0.vt = &lbl_8037CDD8;
    CtorCmdX(&lbl_804CB2F8);
    lbl_804CB2F8.vt = &lbl_8037CD80;
    CtorCmdX(&lbl_804CB300);
    lbl_804CB300.vt = &lbl_8037CD28;
    CtorCmdX(&lbl_804CB304);
    lbl_804CB304.vt = &lbl_8037CCD0;
    CtorCmdX(&lbl_804CB308);
    lbl_804CB308.vt = &lbl_8037CC78;
    CtorCmdX(&lbl_804CB30C);
    lbl_804CB30C.vt = &lbl_8037CC20;
    CtorCmd(&lbl_804CB310);
    lbl_804CB310.vt = &lbl_8037CBC8;
    CtorCmd(&lbl_804CB314);
    lbl_804CB314.vt = &lbl_8037C858;
    CtorCmd(&lbl_804CB318);
    lbl_804CB318.vt = &lbl_8037C648;
    CtorCmd(&lbl_804CB31C);
    lbl_804CB31C.vt = &lbl_8037C8B0;
    CtorCmd(&lbl_804CB320);
    lbl_804CB320.vt = &lbl_8037CB70;
    CtorCmd(&lbl_804CB324);
    lbl_804CB324.vt = &lbl_8037CB18;
    CtorCmd(&lbl_804CB328);
    lbl_804CB328.vt = &lbl_8037CAC0;
    CtorCmd(&lbl_804CB32C);
    lbl_804CB32C.vt = &lbl_8037CA68;
    CtorCmd(&lbl_804CB330);
    lbl_804CB330.vt = &lbl_8037CA10;
    CtorCmd(&lbl_804CB334);
    lbl_804CB334.vt = &lbl_8037C9B8;
    CtorCmd(&lbl_804CB338);
    lbl_804CB338.vt = &lbl_8037C960;
    CtorCmd(&lbl_804CB33C);
    lbl_804CB33C.vt = &lbl_8037C908;
    CtorCmd(&lbl_804CB340);
    lbl_804CB340.vt = &lbl_8037D0B0;
    CtorCmdY(&lbl_804CB344);
    lbl_804CB344.vt = &lbl_8037D04C;
    CtorCmdY(&lbl_804CB348);
    lbl_804CB348.vt = &lbl_8037CFE8;
    CtorCmd(&lbl_804CB350);
    lbl_804CB350.vt = &lbl_8037CF90;
    CtorCmd(&lbl_804CB358);
    lbl_804CB358.vt = &lbl_8037CF38;
    CtorCmd(&lbl_804CB35C);
    lbl_804CB35C.vt = &lbl_8037D108;
    CtorCmd(&lbl_804CB360);
    lbl_804CB360.vt = &lbl_8037C800;
    CtorCmd(&lbl_804CB364);
    lbl_804CB364.vt = &lbl_8037C438;
    CtorCmd(&lbl_804CB368);
    lbl_804CB368.vt = &lbl_8037C3E0;
    CtorCmd(&lbl_804CB36C);
    lbl_804CB36C.vt = &lbl_8037C7A8;
    CtorCmd(&lbl_804CB370);
    lbl_804CB370.vt = &lbl_8037C750;
    CtorCmd(&lbl_804CB374);
    lbl_804CB374.vt = &lbl_8037C6F8;
    CtorCmd(&lbl_804CB378);
    lbl_804CB378.vt = &lbl_8037C6A0;
    CtorCmd(&lbl_804CB37C);
    lbl_804CB37C.vt = &lbl_8037C5F0;
    CtorCmd(&lbl_804CB380);
    lbl_804CB380.vt = &lbl_8037C598;
    CtorCmd(&lbl_804CB384);
    lbl_804CB384.vt = &lbl_8037C540;
    CtorCmd(&lbl_804CB388);
    lbl_804CB388.vt = &lbl_8037C4E8;
    CtorCmd(&lbl_804CB38C);
    lbl_804CB38C.vt = &lbl_8037C490;
    CtorMenuList(&lbl_803CAA20, lbl_8037B268);
    CtorMenuList(&lbl_803CAA2C, lbl_8037B2FC);
    CtorCmdW(&lbl_804CB390);
    lbl_804CB390.vt = &lbl_8037C388;
    CtorMenuV(&lbl_803CAA38, sList0A0);
    CtorCmdW(&lbl_804CB394);
    lbl_804CB394.vt = &lbl_8037C330;
    CtorMenuV(&lbl_803CAA44, lbl_804CA0C8);
    lbl_803CAA44.vt = &lbl_8037BC80;
    CtorCmdW(&lbl_804CB398);
    lbl_804CB398.vt = &lbl_8037C2D8;
    CtorMenuV(&lbl_803CAA50, sList0C0);
    CtorCmd(&lbl_804CB39C);
    lbl_804CB39C.vt = &lbl_8037C280;
    CtorCmd(&lbl_804CB3A0);
    lbl_804CB3A0.vt = &lbl_8037C228;
    CtorCmd(&lbl_804CB3A4);
    lbl_804CB3A4.vt = &lbl_8037C1D0;
    CtorCmd(&lbl_804CB3A8);
    lbl_804CB3A8.vt = &lbl_8037C178;
    CtorCmd(&lbl_804CB3AC);
    lbl_804CB3AC.vt = &lbl_8037C120;
    CtorMenu(&lbl_804CB3B0, sList0F8);
    CtorCmdW(&lbl_804CB3B8);
    lbl_804CB3B8.vt = &lbl_8037C0C8;
    CtorMenuV(&lbl_803CAA5C, sList110);
    CtorCmdZ(&lbl_804CB3BC);
    lbl_804CB3BC.vt = &lbl_8037C070;
    CtorCmdZ(&lbl_804CB3C0);
    lbl_804CB3C0.vt = &lbl_8037C018;
    CtorMenuW(&lbl_803CAA68, sList130);
    lbl_803CAA68.vt = &lbl_8037BBEC;
    CtorCmdZ(&lbl_804CB3C4);
    lbl_804CB3C4.vt = &lbl_8037BFC0;
    CtorCmdZ(&lbl_804CB3C8);
    lbl_804CB3C8.vt = &lbl_8037BF68;
    CtorCmdZ(&lbl_804CB3CC);
    lbl_804CB3CC.vt = &lbl_8037BF10;
    CtorMenuU(&lbl_803CAA74, sList13C);
    lbl_803CAA74.vt = &lbl_8037BB50;
    CtorMenuU(&lbl_803CAA80, sList13C);
    lbl_803CAA80.vt = &lbl_8037BAB4;
    CtorMenuU(&lbl_803CAA8C, sList13C);
    lbl_803CAA8C.vt = &lbl_8037BA18;
    CtorMenuW(&lbl_803CAA98, sList13C);
    lbl_803CAA98.vt = &lbl_8037B984;
    CtorMenuW(&lbl_803CAAA4, sList13C);
    lbl_803CAAA4.vt = &lbl_8037B8F0;
    CtorMenuU(&lbl_803CAAB0, sList13C);
    lbl_803CAAB0.vt = &lbl_8037B854;
    CtorCmdW(&lbl_804CB3D0);
    lbl_804CB3D0.vt = &lbl_8037BEB8;
    CtorMenuV(&lbl_803CAABC, sList158);
    lbl_803CAABC.vt = &lbl_8037B7C0;
    CtorCmdW(&lbl_804CB3D4);
    lbl_804CB3D4.vt = &lbl_8037BE60;
    CtorMenuV(&lbl_803CAAC8, sList178);
    lbl_803CAAC8.vt = &lbl_8037B72C;
    fn_80111B34(&lbl_803CAAE0);
    __register_global_object(&lbl_803CAAE0, fn_80111C24, &sChain);
    CtorMenuU(&lbl_803CAB08, sList148);
    lbl_803CAB08.vt = &lbl_8037B690;
    CtorCmdW(&lbl_804CB3DC);
    lbl_804CB3DC.vt = &lbl_8037BE08;
    CtorMenuV(&lbl_803CAB14, sList198);
    lbl_803CAB14.vt = &lbl_8037B5FC;
    CtorItemRef(&lbl_804CB3E8, 0);
    CtorMenuU(&lbl_803CAB20, sList148);
    lbl_803CAB20.vt = &lbl_8037B560;
    CtorCmd0(&lbl_804CB3F0);
    lbl_804CB3F0.vt = &lbl_8037BDA8;
    CtorMenu(&lbl_803CAB2C, sList200);
    lbl_803CAB2C.vt = &lbl_8037B4CC;
}
#pragma use_lmw_stmw reset
}
