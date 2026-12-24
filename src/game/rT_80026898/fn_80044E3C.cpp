/* fn_80044E3C starts E_BMapMenuSeq, the process of a unit's command menu on the battle map. Its script is all the data of
   the original file: .data 0x8037A1E8-0x8037AB10 with the strings in .rodata 0x80361740-0x803618D0 and .sdata2
   0x804CCE38-0x804CCE58. */
#include "game/rT_80026898/types.h"
#pragma readonly_strings on /* the message ids are .rodata, the short ones .sdata2 */
extern "C" {
void* fn_80081194(void*, void*);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* Callbacks of the script; they get the process as argument */
void fn_800312BC(void);
void fn_800312E8(void);
void fn_80031344(void);
void fn_8003CA20(void*);
void fn_8003CA88(void*);
void fn_8003CAF0(void*);
void fn_8003CB54(void*);
void fn_8003CBB8(void*);
void fn_8003CC1C(void*);
void fn_8003CC80(void*);
void fn_8003CCE4(void*);
void fn_8003CF54(void*);
void fn_8003CF94(void*);
void fn_8003D1D0(void*);
void fn_8003D2A8(void*);
void fn_8003D30C(void*);
void fn_8003D694(void*);
void fn_8003D6D4(void*);
void fn_8003D738(void*);
void fn_8003D79C(void*);
void fn_8003D854(void*);
void fn_8003D90C(void*);
void fn_8003D9C4(void*);
void fn_8003DA7C(void*);
void fn_8003DB34(void*);
void fn_8003DBEC(void*);
void fn_8003DCAC(void*);
void fn_8003F6BC(void*);
void fn_8003FA9C(void*);
void fn_8003FB34(void*);
void fn_8003FC90(void*);
void fn_8003FDAC(void*);
void fn_80044B60(void);
void fn_80044B70(void);
void fn_80044B90(void);
void fn_80044BCC(void);
void fn_80044C28(void);
void fn_80044C64(void);
void fn_80044CE8(void*);
void fn_80044D38(void*);
void fn_80044DC4(void);
void fn_8004A870(void*);
void fn_8004A9B4(void*);
void fn_8004A9C8(void*);
void fn_8004A9DC(void*);
void fn_8004AADC(void*);
void fn_8004AB18(void*);
void fn_800524B4(void*);
void fn_800656BC(void*);
int fn_800A1140(void*);
int fn_800A1204(void*);
int fn_800A14C0(void*);
int fn_800A1584(void*);
void fn_80193014(void);

/* The menu sets the action (lbl_803CA870 + 0xC), then the script goes to the label of the action. There the player chooses
   what the action needs: weapon or item, target. The names of the choices stay on the screen in a stack of text windows
   (fn_800310E4). fn_8004564C carries out the action when the script has ended; 0 is none.
   Command words: see lbl_803789A0 (rA_800068A0/fn_80023360.cpp) and rJ_800799AC/NOTES.md. Also used here:
     0x1202, 0x1203 do nothing                                0x2204 call if the menu was cancelled
     0x2010 goto if the function returns nonzero              0x220A next window of the stack: text of the message id
   fn_800312BC closes the last window, fn_800312E8 all of them. */
void* lbl_8037A1E8[] = {
    (void*)0x2003, (void*)"E_BMapMenuSeq",
    (void*)0x1001,                     /* 0: the menu */
    (void*)0x200F, (void*)fn_8004A870,
    (void*)0x100A,
    (void*)0x00011201,
    (void*)0x01021200,                 /* 0x01 wait */
    (void*)0x0F031200,                 /* 0x0F attack */
    (void*)0x15041200,                 /* 0x15, 0x16, 0x41: attacks with a skill */
    (void*)0x16051200,
    (void*)0x41061200,
    (void*)0x20071200,                 /* 0x20 evil eye */
    (void*)0x28081200,                 /* 0x28 attack on an object of the map */
    (void*)0x2B091200,                 /* 0x2B, 0x32: with a shooter */
    (void*)0x32091200,
    (void*)0x100A1200,                 /* 0x10 staves */
    (void*)0x020B1200,                 /* 0x02 items */
    (void*)0x060C1200,                 /* 0x06 trade */
    (void*)0x130E1200,                 /* 0x13 shove */
    (void*)0x19101200,                 /* 0x19 catch */
    (void*)0x1A111200,                 /* 0x1A rescue */
    (void*)0x1B131200,                 /* 0x1B put down */
    (void*)0x07181200,                 /* 0x07 talk */
    (void*)0x4E1A1200,                 /* 0x4E greet */
    (void*)0x0D021200,                 /* 0x0D conquer */
    (void*)0x2A021200,                 /* 0x2A arrive */
    (void*)0x1C141200,                 /* 0x1C, 0x1D: hand over a rescued unit, take it over */
    (void*)0x1D161200,
    (void*)0x08191200,                 /* 0x08: there is no label 0x19 */
    (void*)0x09021200,                 /* 0x09 visit */
    (void*)0x0E021200,                 /* 0x0E escape */
    (void*)0x140F1200,                 /* 0x14 shove two tiles */
    (void*)0x111F1200,                 /* 0x11 steal */
    (void*)0x171D1200,
    (void*)0x181E1200,
    (void*)0x0B211200,                 /* 0x0B door */
    (void*)0x0C221200,                 /* 0x0C chest */
    (void*)0x37021200,                 /* 0x37 light a torch */
    (void*)0x3B021200,                 /* 0x3B put out a fire */
    (void*)0x33231200,                 /* 0x33 give an order, 0x34 a request */
    (void*)0x34241200,
    (void*)0x21021200,                 /* 0x21 call reinforcements */
    (void*)0x23261200,                 /* 0x23, 0x22: the skills SID_BOON and SID_BLESSING */
    (void*)0x22021200,
    (void*)0x1F281200,                 /* 0x1F howl */
    (void*)0x12291200,                 /* the five songs of the herons, three actions for each */
    (void*)0x402A1200,
    (void*)0x2C2B1200,
    (void*)0x422C1200,
    (void*)0x432D1200,
    (void*)0x442E1200,
    (void*)0x452F1200,
    (void*)0x46301200,
    (void*)0x47311200,
    (void*)0x48321200,
    (void*)0x49331200,
    (void*)0x4A341200,
    (void*)0x4B351200,
    (void*)0x4C361200,
    (void*)0x4D371200,
    (void*)0x3C381200,                 /* 0x3C healing hand */
    (void*)0x3D391200,                 /* 0x3D to 0x3F: transform, transform halfway, change back */
    (void*)0x3E3A1200,
    (void*)0x3F3B1200,
    (void*)0x1E3C1200,                 /* 0x1E flutter */
    (void*)0x2F021200,                 /* 0x2F falling rocks */
    (void*)0x54911001,                 /* a label that no goto uses */

    (void*)0x00041001,                 /* 4, 5, 6, 8: the names of the special attacks */
    (void*)0x220A, (void*)"MMM_GAMBLE",
    (void*)0x003F100C,
    (void*)0x00051001,
    (void*)0x220A, (void*)"MMM_FAIRNESS",
    (void*)0x003F100C,
    (void*)0x00061001,
    (void*)0x220A, (void*)"MMM_WARMUP",
    (void*)0x003F100C,
    (void*)0x00081001,
    (void*)0x220A, (void*)"MMM_FRAGT",
    (void*)0x003F100C,
    (void*)0x00031001,                 /* 3: attack */
    (void*)0x1202,
    (void*)0x220A, (void*)"MMM_ATTACK",
    (void*)0x003F1001,                 /* 0x3F: the weapon, .. */
    (void*)0x200F, (void*)fn_8004A9B4,
    (void*)0x100A,
    (void*)0x1203,
    (void*)0x200F, (void*)fn_80044B60,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x200F, (void*)fn_80044B90,
    (void*)0x200F, (void*)fn_8003F6BC, /* .. then the target */
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x003F1201,
    (void*)0x200F, (void*)fn_80044C64,
    (void*)0x0002100C,

    (void*)0x00091001,                 /* 9: shooters, the same two steps */
    (void*)0x220A, (void*)"MMM_SH",
    (void*)0x200F, (void*)fn_8004A9C8,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x200F, (void*)fn_80044BCC,
    (void*)0x200F, (void*)fn_8003FA9C,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x00091201,
    (void*)0x200F, (void*)fn_80044C64,
    (void*)0x0002100C,

    (void*)0x000A1001,                 /* 0xA: staves */
    (void*)0x1202,
    (void*)0x220A, (void*)"MMM_ROD",
    (void*)0x200F, (void*)fn_8004A9DC,
    (void*)0x100A,
    (void*)0x1203,
    (void*)0x200F, (void*)fn_80044B60,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x200F, (void*)fn_80044C28,
    (void*)0x00022011, (void*)fn_80044CE8, /* no target to choose: done */
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x000A1201,
    (void*)0x200F, (void*)fn_80044C64,
    (void*)0x0002100C,

    (void*)0x000C1001,                 /* 0xC: trade */
    (void*)0x220A, (void*)"MMM_ITRADE",
    (void*)0x200F, (void*)fn_8003CCE4,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x003E1001,                 /* 0x3E: the trade window; it may take away what kept a unit transformed */
    (void*)0x200F, (void*)fn_800312E8,
    (void*)0x200F, (void*)fn_800656BC,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80044B60,
    (void*)0x200F, (void*)fn_80044B70,
    (void*)0x200F, (void*)fn_80044D38,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80044DC4,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x000D1001,                 /* 0xD: trade, from the item menu */
    (void*)0x220A, (void*)"MMM_ITRADE",
    (void*)0x200F, (void*)fn_8003CCE4,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x000B1201,
    (void*)0x003E100C,
    (void*)0x000B1001,                 /* 0xB: items */
    (void*)0x220A, (void*)"MMM_ITEM",
    (void*)0x200F, (void*)fn_8004AADC,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80044B60,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1200,
    (void*)0x1201,
    (void*)0x290D1200,
    (void*)0x200F, (void*)fn_80044C28,
    (void*)0x00022011, (void*)fn_80044CE8,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x000B1201,
    (void*)0x0002100C,

    (void*)0x000E1001,                 /* 0xE, 0xF: shove; from here on most actions only need the target */
    (void*)0x220A, (void*)"MMM_TACKLE1",
    (void*)0x200F, (void*)fn_8003CA20,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x000F1001,
    (void*)0x220A, (void*)"MMM_TACKLE2",
    (void*)0x200F, (void*)fn_8003CA88,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x00101001,                 /* 0x10: catch */
    (void*)0x220A, (void*)"MMM_CATCH",
    (void*)0x200F, (void*)fn_8003CC80,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x00111001,                 /* 0x11: rescue */
    (void*)0x220A, (void*)"MMM_RESCUE",
    (void*)0x200F, (void*)fn_8003CAF0,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x00122010, (void*)fn_800A1204, /* to 0x12 if the chapter has an event for these units */
    (void*)0x0002100C,
    (void*)0x00121001,
    (void*)0x200F, (void*)fn_800312BC,
    (void*)0x200F, (void*)fn_80193014,
    (void*)0x200F, (void*)fn_800A1140,
    (void*)0x100A,
    (void*)0x1200,
    (void*)0x0002100C,
    (void*)0x00131001,                 /* 0x13: put down */
    (void*)0x220A, (void*)"MMM_DROPOFF",
    (void*)0x200F, (void*)fn_8003CC1C,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,

    (void*)0x00181001,                 /* 0x18: talk */
    (void*)0x220A, (void*)"MMM_TALK",
    (void*)0x200F, (void*)fn_8003CF54,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x001A1001,                 /* 0x1A: greet */
    (void*)0x220A, (void*)"MMM_GREET",
    (void*)0x200F, (void*)fn_8003CF94,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,

    (void*)0x00141001,                 /* 0x14, 0x16: hand over, take over; 0x15 and 0x17 run an event like 0x12 */
    (void*)0x220A, (void*)"MMM_CSEND",
    (void*)0x200F, (void*)fn_8003CBB8,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x00152010, (void*)fn_800A1584,
    (void*)0x0002100C,
    (void*)0x00151001,
    (void*)0x200F, (void*)fn_800312BC,
    (void*)0x200F, (void*)fn_80193014,
    (void*)0x200F, (void*)fn_800A14C0,
    (void*)0x100A,
    (void*)0x1200,
    (void*)0x0002100C,
    (void*)0x00161001,
    (void*)0x220A, (void*)"MMM_CRECV",
    (void*)0x200F, (void*)fn_8003CB54,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x00172010, (void*)fn_800A1584,
    (void*)0x0002100C,
    (void*)0x00171001,
    (void*)0x200F, (void*)fn_800312BC,
    (void*)0x200F, (void*)fn_80193014,
    (void*)0x200F, (void*)fn_800A14C0,
    (void*)0x100A,
    (void*)0x1200,
    (void*)0x0002100C,

    (void*)0x001D1001,                 /* 0x1D, 0x1E: nothing to choose */
    (void*)0x0002100C,
    (void*)0x001E1001,
    (void*)0x0002100C,

    (void*)0x001F1001,                 /* 0x1F: steal */
    (void*)0x220A, (void*)"MMM_STEAL",
    (void*)0x00401001,                 /* 0x40: the target, then its item */
    (void*)0x200F, (void*)fn_8003D1D0,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x200F, (void*)fn_8004AB18,
    (void*)0x00401201,
    (void*)0x0002100C,
    (void*)0x00211001,                 /* 0x21: door */
    (void*)0x220A, (void*)"MMM_DOOR",
    (void*)0x200F, (void*)fn_8003D30C,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x00221001,                 /* 0x22: chest */
    (void*)0x220A, (void*)"MMM_TBOX",
    (void*)0x200F, (void*)fn_8003D2A8,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,

    (void*)0x00231001,                 /* 0x23, 0x24: the target of an order or a request */
    (void*)0x00241001,
    (void*)0x200F, (void*)fn_800524B4,
    (void*)0x100A,
    (void*)0x0002100C,

    (void*)0x00261001,                 /* 0x26: SID_BOON; the id is "M" + "earth" in Shift-JIS */
    (void*)0x220A, (void*)"M\x92\x6E",
    (void*)0x0002100C,
    (void*)0x00281001,                 /* 0x28: "M" + "howl" */
    (void*)0x220A, (void*)"M\x99\xF4\x9A\x4B",
    (void*)0x200F, (void*)fn_8003D694,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,

    (void*)0x00291001,                 /* 0x29 to 0x37: the songs; the third action of each has no target to choose */
    (void*)0x220A, (void*)"MMM_CHANT",
    (void*)0x200F, (void*)fn_8003D6D4,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x002A1001,
    (void*)0x220A, (void*)"MMM_CHANT",
    (void*)0x200F, (void*)fn_8003D738,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x002B1001,
    (void*)0x220A, (void*)"MMM_CHANT",
    (void*)0x0002100C,
    (void*)0x002C1001,
    (void*)0x220A, (void*)"MMM_BLISS",
    (void*)0x200F, (void*)fn_8003D79C,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x002D1001,
    (void*)0x220A, (void*)"MMM_BLISS",
    (void*)0x200F, (void*)fn_8003D854,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x002E1001,
    (void*)0x220A, (void*)"MMM_BLISS",
    (void*)0x0002100C,
    (void*)0x002F1001,
    (void*)0x220A, (void*)"MMM_SORROW",
    (void*)0x200F, (void*)fn_8003D90C,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x00301001,
    (void*)0x220A, (void*)"MMM_SORROW",
    (void*)0x200F, (void*)fn_8003D9C4,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x00311001,
    (void*)0x220A, (void*)"MMM_SORROW",
    (void*)0x0002100C,
    (void*)0x00321001,
    (void*)0x220A, (void*)"MMM_VALIANT",
    (void*)0x200F, (void*)fn_8003DA7C,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x00331001,
    (void*)0x220A, (void*)"MMM_VALIANT",
    (void*)0x200F, (void*)fn_8003DB34,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x00341001,
    (void*)0x220A, (void*)"MMM_VALIANT",
    (void*)0x0002100C,
    (void*)0x00351001,
    (void*)0x220A, (void*)"MMM_FULLRECOVER",
    (void*)0x200F, (void*)fn_8003DBEC,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x00361001,
    (void*)0x220A, (void*)"MMM_FULLRECOVER",
    (void*)0x200F, (void*)fn_8003DCAC,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x00371001,
    (void*)0x220A, (void*)"MMM_FULLRECOVER",
    (void*)0x0002100C,

    (void*)0x00381001,                 /* 0x38: healing hand */
    (void*)0x220A, (void*)"MMM_HEALHAND",
    (void*)0x200F, (void*)fn_8003FC90,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x00071001,                 /* 7: evil eye */
    (void*)0x220A, (void*)"MMM_EVILEYE",
    (void*)0x200F, (void*)fn_8003FDAC,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,
    (void*)0x00391001,                 /* 0x39 to 0x3B: transformation */
    (void*)0x220A, (void*)"MMM_METAMOR",
    (void*)0x0002100C,
    (void*)0x003A1001,
    (void*)0x220A, (void*)"MMM_HMETAMOR",
    (void*)0x0002100C,
    (void*)0x003B1001,
    (void*)0x220A, (void*)"MMM_DEMETAMOR",
    (void*)0x0002100C,
    (void*)0x003C1001,                 /* 0x3C: flutter */
    (void*)0x220A, (void*)"MMM_FLUTTER",
    (void*)0x200F, (void*)fn_8003FB34,
    (void*)0x100A,
    (void*)0x2204, (void*)fn_800312BC,
    (void*)0x1201,
    (void*)0x0002100C,

    (void*)0x00011001,                 /* 1: the menu was cancelled */
    (void*)0x200F, (void*)fn_800312E8,
    (void*)0x0063100C,
    (void*)0x00021001,                 /* 2: the choice is complete; the windows close one after the other */
    (void*)0x200F, (void*)fn_80031344,
    (void*)0x00631001,                 /* 0x63: end */
    0,
};
#else
extern char lbl_8037A1E8[];
#endif

void fn_80044E3C(void* a) {
    fn_80081194(lbl_8037A1E8, a);
}
}
