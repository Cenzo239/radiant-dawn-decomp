#include "game/rC2_8005259C/decls.h"
#include "game/rC2_8005259C/u_80057D44.h"
#pragma use_lmw_stmw on

/* ==== The data of the original file 0x800577BC-0x800601E4, except its string pool (u_80057D44_str.h) ====
 * The other files only declare what they use (u_80057D44.h, decls.h, labels.h). It stands here, behind the functions
 * that use several of its objects at once: the compiler reaches an object it already knows from the start of .data
 * (fn_80058944, fn_8005EE4C), and the original reaches each one by name. */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {

/* ---- .sbss 0x804CB418-0x804CB558 ---- */

Unit* lbl_804CB418; /* unit whose panel is on the screen (fn_80059B18, fn_8005A428, fn_8005AF98) */

/* Entries and menus: u_80057D44.h says which is which */
signed char lbl_804CB41C;
SallyItem lbl_804CB420;
signed char lbl_804CB424;
SallyItem lbl_804CB428;
signed char lbl_804CB42C;
SallyItem lbl_804CB430;
signed char lbl_804CB434;
SallyMenu lbl_804CB438;

signed char lbl_804CB440;
SallyItem lbl_804CB444;
signed char lbl_804CB448;
SallyItem lbl_804CB44C;
signed char lbl_804CB450;
SallyMenu lbl_804CB458;

signed char lbl_804CB460;
SallyItem lbl_804CB464;
signed char lbl_804CB468;
SallyItem lbl_804CB46C;
signed char lbl_804CB470;
SallyItem lbl_804CB474;
signed char lbl_804CB478;
SallyItem lbl_804CB47C;
signed char lbl_804CB480;
SallyMenu lbl_804CB488;

signed char lbl_804CB490;
SallyItem lbl_804CB494;
signed char lbl_804CB498;
SallyItem lbl_804CB49C;
signed char lbl_804CB4A0;
SallyItem lbl_804CB4A4;
signed char lbl_804CB4A8;
SallyItem lbl_804CB4AC;
signed char lbl_804CB4B0;
SallyTalkItem lbl_804CB4B8;
signed char lbl_804CB4C0;
SallyItem lbl_804CB4C4;
signed char lbl_804CB4C8;
SallyMenu lbl_804CB4D0;

signed char lbl_804CB4D8;
SallyItem lbl_804CB4DC;
signed char lbl_804CB4E0;
SallyItem lbl_804CB4E4;
signed char lbl_804CB4E8;
SallyItem lbl_804CB4EC;
signed char lbl_804CB4F0;
SallyItem lbl_804CB4F4;
signed char lbl_804CB4F8;
SallyTalkItem lbl_804CB500;
signed char lbl_804CB508;
SallyItem lbl_804CB50C;
signed char lbl_804CB510;
SallyItem lbl_804CB514;
signed char lbl_804CB518;
SallyItem lbl_804CB51C;
signed char lbl_804CB520;
SallyItem lbl_804CB524;
signed char lbl_804CB528;
SallyItem lbl_804CB52C;
signed char lbl_804CB530;
SallyItem lbl_804CB534;
signed char lbl_804CB538;
SallyItem lbl_804CB53C;
signed char lbl_804CB540;
SallyMenu lbl_804CB548;

u8 lbl_804CB550;           /* number of the entry chosen last (0x80-0x9A): the menu opens on it */
const char** lbl_804CB554; /* message ids in use: lbl_8037E1E8 or lbl_8037E218 */

/* ---- .data 0x8037E108-0x8037F7B0, the strings of the scripts and lists in .rodata 0x80361D20-0x80361F9A ---- */

/* Functions of the scripts; most of them get the process as argument */
typedef void SallyFn(void);
SallyFn fn_80057CBC, fn_80057D14, fn_80057D44, fn_80057E2C, fn_8005804C, fn_800581CC, fn_800581E0, fn_80058798;
SallyFn fn_80058848, fn_80058944, fn_80058CF8, fn_80058DFC, fn_80059134, fn_800592F0, fn_8005946C, fn_800595A8;
SallyFn fn_80059704, fn_800598E0, fn_80059B18, fn_8005A3B4, fn_8005A428, fn_8005AEE0, fn_8005AF14, fn_8005AF98;
SallyFn fn_8005B4B4, fn_8005B508, fn_8005B690, fn_8005B6E4, fn_8005B86C, fn_8005B8C0, fn_8005BA48, fn_8005BACC;
SallyFn fn_8005BC54, fn_8005BCD8, fn_8005BE60, fn_8005BEB4, fn_8005C03C, fn_8005C090, fn_8005C218, fn_8005C26C;
SallyFn fn_8005C3F4, fn_8005C448, fn_8005C5D0, fn_8005C624, fn_8005C7AC, fn_8005C800, fn_8005C988, fn_8005C9DC;
SallyFn fn_8005CB64, fn_8005CBB0, fn_8005CD38, fn_8005CD8C, fn_8005CF14, fn_8005CF68, fn_8005D0F0, fn_8005D124;
SallyFn fn_8005D15C, fn_8005D190, fn_8005D1C8, fn_8005D20C, fn_8005D244, fn_8005D2FC, fn_8005D368, fn_8005D3B4;
SallyFn fn_8005D3EC, fn_8005D414, fn_8005D474, fn_8005D628, fn_8005D648, fn_80063A80, fn_800C7FA0, fn_800C7FC4;
SallyFn fn_801E58A0;

#pragma push
#pragma pool_strings off /* these strings are objects of their own, before the pool */
#pragma readonly_strings on

/* Command words of the scripts: bits 0-15 the command, bits 16-31 its argument
 *   0x1001 label                                 0x1206 waits for the map camera
 *   0x1007 ends if the process exists already    0x2003 name of the process
 *   0x100A waits one frame                       0x2004 called when the process ends
 *   0x100B sleeps for good                       0x2005 called every frame, after the script
 *   0x100C goto                                  0x200F call
 *   0x1023 the parent does not wait any more     0x2011 goto if the function returns 0
 *   0x1104 waits for the end of the fade         0x201A called every frame, until it ends the loop or jumps
 *   0x1200 goto (bits 16-23) if the entry        0x2102, 0x2103 screen fade: mode (argument), milliseconds
 *          chosen in the menu is bits 24-31
 *   0x1201 goto if the menu was cancelled */

/* A process that does nothing: fn_80058944 creates it as a child of the map cursor, and then ends every process of this
 * name (which it takes from the string pool) */
void* lbl_8037E108[5] = {
    (void*)0x2003, (void*)"E_SallyToken",
    (void*)0x1007,
    (void*)0x100B,
    0,
};

/* The map cursor, a child of the main process */
void* lbl_8037E11C[11] = {
    (void*)0x2003, (void*)"BMapSallyCursorProc",
    (void*)0x54911001, /* a label that no goto uses, like the two of BMapSallyProc */
    (void*)0x100A,
    (void*)0x1001,
    (void*)0x201A, (void*)fn_80057D14,
    (void*)0x00011001,
    (void*)0x201A, (void*)fn_80057CBC,
    0,
};

/* Moves a unit to the tile of the unit it changes places with, on a curve (fn_8005A428) */
void* lbl_8037E148[8] = {
    (void*)0x100A,
    (void*)0x2004, (void*)fn_8005804C,
    (void*)0x200F, (void*)fn_80057E2C,
    (void*)0x201A, (void*)fn_80057D44,
    0,
};

/* Entries of the menus, from top to bottom */
SallyItem* lbl_8037E168[4] = { &lbl_804CB420, &lbl_804CB428, &lbl_804CB430, 0 };
SallyItem* lbl_8037E178[3] = { &lbl_804CB444, &lbl_804CB44C, 0 };
SallyItem* lbl_8037E184[5] = { &lbl_804CB464, &lbl_804CB46C, &lbl_804CB474, &lbl_804CB47C, 0 };
SallyItem* lbl_8037E198[7] = {
    &lbl_804CB494, &lbl_804CB49C, &lbl_804CB4A4, &lbl_804CB4AC, (SallyItem*)&lbl_804CB4B8, &lbl_804CB4C4, 0,
};
SallyItem* lbl_8037E1B4[13] = {
    &lbl_804CB4DC, &lbl_804CB4E4, &lbl_804CB4EC, &lbl_804CB4F4, (SallyItem*)&lbl_804CB500, &lbl_804CB50C, &lbl_804CB514,
    &lbl_804CB51C, &lbl_804CB524, &lbl_804CB52C, &lbl_804CB534, &lbl_804CB53C, 0,
};

/* Message ids (lbl_804CB554) of the screen before a battle: +0x40 of the main process is 1, 2, 3 or 6 */
const char* lbl_8037E1E8[12] = {
    "MESS_CONFIRM_BEGINBTL_SALLY", /* 0: the question of the entry that leaves the screen */
    "MESS_SALLY_HELP00",           /* 1: help text of the menus */
    "MESS_SALLY_HELP01",           /* 2-6: of the map cursor (fn_80059B18) */
    "MESS_SALLY_HELP02",
    "MESS_SALLY_HELP03",
    "MESS_SALLY_HELP04",
    "MESS_SALLY_HELP05",
    "MESS_SALLY_HELP06",           /* 7-10: while a unit is changing places (fn_8005A428) */
    "MESS_SALLY_HELP07",
    "MESS_SALLY_HELP08",
    "MESS_SALLY_HELP09",
    "MESS_SALLY_HELP10",           /* 11: on a unit, while the map is only looked at (fn_8005AF98) */
};
/* The same for the screens that no battle follows: 4 and 5 */
const char* lbl_8037E218[12] = {
    "MESS_CONFIRM_EXIT_SALLY",
    "MESS_SPECIAL_SALLY_HELP00",
    "MESS_SPECIAL_SALLY_HELP01",
    "MESS_SPECIAL_SALLY_HELP02",
    "MESS_SPECIAL_SALLY_HELP03",
    "MESS_SPECIAL_SALLY_HELP04",
    "MESS_SPECIAL_SALLY_HELP05",
    "MESS_SPECIAL_SALLY_HELP06",
    "MESS_SPECIAL_SALLY_HELP07",
    "MESS_SPECIAL_SALLY_HELP08",
    "MESS_SPECIAL_SALLY_HELP09",
    "MESS_SPECIAL_SALLY_HELP10",
};

/* A screen of an entry: the map cursor stops, `open` creates the process of the screen and the script waits for its
 * end, `after` puts the help bar back, the cursor goes on and the script goes back to the menu at `back` */
#define SALLY_SCREEN(label, open, after, back) \
    (void*)((label) << 16 | 0x1001), \
    (void*)0x200F, (void*)fn_800581E0, \
    (void*)0x200F, (void*)open, \
    (void*)0x201A, (void*)after, \
    (void*)0x200F, (void*)fn_800581CC, \
    (void*)((back) << 16 | 0x100C)

/* The main process: fn_800581F4 and fn_8005840C create it. Its field +0x40 (1-6) is the kind of screen: the
 * entries of the menus test it. */
void* lbl_8037E248[338] = {
    (void*)0x2003, (void*)"BMapSallyProc",
    (void*)0x54911001,
    (void*)0x2004, (void*)fn_80059704,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80063A80,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x200F, (void*)fn_80058798, /* requests the stock of the shops */
    (void*)0x1206,
    (void*)0x201A, (void*)fn_80058848, /* waits until it is loaded */
    (void*)0x2005, (void*)fn_801E58A0,
    (void*)0x2011, (void*)fn_800C7FA0, /* if the screen is faded out, fades it in, by the colour it has */
    (void*)0x00022103, (void*)300,
    (void*)0x100C,
    (void*)0x2011, (void*)fn_800C7FC4,
    (void*)0x00052103, (void*)300,
    (void*)0x100C,
    (void*)0x1001,                     /* 0: start */
    (void*)0x200F, (void*)fn_80058944,
    (void*)0x200F, (void*)fn_80058CF8,

    (void*)0x00011001,                 /* 1: main menu */
    (void*)0x200F, (void*)fn_80058DFC,
    (void*)0x0006100C,
    (void*)0x00021001,                 /* 2: outfit */
    (void*)0x200F, (void*)fn_80059134,
    (void*)0x0006100C,
    (void*)0x00031001,                 /* 3: shops */
    (void*)0x200F, (void*)fn_800592F0,
    (void*)0x0006100C,
    (void*)0x00041001,                 /* 4: training */
    (void*)0x200F, (void*)fn_8005946C,
    (void*)0x0006100C,
    (void*)0x00051001,                 /* 5: library */
    (void*)0x200F, (void*)fn_800595A8,
    (void*)0x0006100C,

    (void*)0x00061001,                 /* 6: the choice; the entries store their number (0x80-0x9A) */
    (void*)0x00071201,
    (void*)0x80201200,                 /* units */
    (void*)0x81071200,                 /* positions */
    (void*)0x82091200,                 /* map */
    (void*)0x830D1200,                 /* items */
    (void*)0x840E1200,                 /* conversation */
    (void*)0x860F1200,                 /* items (outfit) */
    (void*)0x88101200,                 /* weapon shop */
    (void*)0x89111200,                 /* item shop */
    (void*)0x8A121200,                 /* sale */
    (void*)0x8B131200,                 /* forge */
    (void*)0x8D141200,                 /* bonus experience */
    (void*)0x8E151200,                 /* skills */
    (void*)0x8F161200,                 /* supports */
    (void*)0x90171200,                 /* conversation (outfit) */
    (void*)0x92181200,                 /* battle results */
    (void*)0x93191200,                 /* (no entry has this number) */
    (void*)0x941A1200,                 /* dictionary */
    (void*)0x951B1200,                 /* chart of the characters */
    (void*)0x961E1200,                 /* back to the base */
    (void*)0x97211200,                 /* status */
    (void*)0x98221200,                 /* settings */
    (void*)0x99231200,                 /* save */
    (void*)0x9A1C1200,                 /* start of the battle, end of the screen */
    (void*)0x54911001,

    (void*)0x00071001,                 /* 7: positions: the map cursor */
    (void*)0x200F, (void*)fn_800598E0,
    (void*)0x00081001,                 /* 8 */
    (void*)0x201A, (void*)fn_80059B18,
    (void*)0x000B1001,                 /* 11: a tile is chosen, now the other one */
    (void*)0x200F, (void*)fn_8005A3B4,
    (void*)0x000C1001,                 /* 12 */
    (void*)0x201A, (void*)fn_8005A428,
    (void*)0x200F, (void*)fn_8005AEE0,
    (void*)0x0007100C,
    (void*)0x00091001,                 /* 9: map */
    (void*)0x200F, (void*)fn_8005AF14,
    (void*)0x000A1001,                 /* 10 */
    (void*)0x201A, (void*)fn_8005AF98,
    (void*)0x0001100C,

    SALLY_SCREEN(13, fn_8005B4B4, fn_8005B508, 1), /* items */
    SALLY_SCREEN(14, fn_8005B690, fn_8005B6E4, 1), /* conversation */
    SALLY_SCREEN(15, fn_8005B86C, fn_8005B8C0, 2), /* items (outfit) */
    SALLY_SCREEN(16, fn_8005BA48, fn_8005BACC, 3), /* weapon shop */
    SALLY_SCREEN(17, fn_8005BC54, fn_8005BCD8, 3), /* item shop */
    SALLY_SCREEN(18, fn_8005BE60, fn_8005BEB4, 3), /* sale */
    SALLY_SCREEN(19, fn_8005C03C, fn_8005C090, 3), /* forge */
    SALLY_SCREEN(20, fn_8005C218, fn_8005C26C, 4), /* bonus experience */
    SALLY_SCREEN(21, fn_8005C3F4, fn_8005C448, 4), /* skills */
    SALLY_SCREEN(22, fn_8005C5D0, fn_8005C624, 2), /* supports */
    SALLY_SCREEN(23, fn_8005C7AC, fn_8005C800, 2), /* conversation (outfit) */
    SALLY_SCREEN(24, fn_8005C988, fn_8005C9DC, 5), /* battle results */
    SALLY_SCREEN(25, fn_8005CB64, fn_8005CBB0, 5), /* number 0x93: opens nothing */
    SALLY_SCREEN(26, fn_8005CD38, fn_8005CD8C, 5), /* dictionary */
    SALLY_SCREEN(27, fn_8005CF14, fn_8005CF68, 5), /* chart of the characters */

    (void*)0x001C1001,                 /* 28: asks whether to leave the screen */
    (void*)0x200F, (void*)fn_8005D244,
    (void*)0x001D1001,                 /* 29: the answer: goes to 39 or to the label in the process (+0x50) */
    (void*)0x200F, (void*)fn_8005D2FC,
    (void*)0x001E1001,                 /* 30: asks whether to go back to the base */
    (void*)0x200F, (void*)fn_8005D368,
    (void*)0x001F1001,                 /* 31: the answer: goes to 38 or to 1 */
    (void*)0x200F, (void*)fn_8005D3B4,

    (void*)0x00201001,                 /* 32: units */
    (void*)0x200F, (void*)fn_800581E0,
    (void*)0x200F, (void*)fn_8005D414,
    (void*)0x201A, (void*)fn_8005D474,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x200F, (void*)fn_800581CC,
    (void*)0x0001100C,
    (void*)0x00211001,                 /* 33: status */
    (void*)0x200F, (void*)fn_800581E0,
    (void*)0x00032103, (void*)133,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_8005D0F0,
    (void*)0x201A, (void*)fn_8005D124,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x200F, (void*)fn_800581CC,
    (void*)0x0001100C,
    (void*)0x00221001,                 /* 34: settings */
    (void*)0x200F, (void*)fn_800581E0,
    (void*)0x00032103, (void*)133,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_8005D15C,
    (void*)0x201A, (void*)fn_8005D190,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x200F, (void*)fn_800581CC,
    (void*)0x0001100C,
    (void*)0x00231001,                 /* 35: save */
    (void*)0x200F, (void*)fn_800581E0,
    (void*)0x00032102, (void*)133,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_8005D1C8,
    (void*)0x00022103, (void*)133,
    (void*)0x201A, (void*)fn_8005D20C,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x200F, (void*)fn_800581CC,
    (void*)0x0001100C,
    (void*)0x00241001,                 /* 36: status screen of the unit under the cursor */
    (void*)0x200F, (void*)fn_8005D628,
    (void*)0x201A, (void*)fn_8005D648, /* goes to the label in the process (+0x50) */
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x54911001,

    (void*)0x00261001,                 /* 38: back to the base */
    (void*)0x00032103, (void*)300,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_8005D3EC,
    (void*)0x1023,
    (void*)0x00271001,                 /* 39: end */
    0,
};
#pragma pop

/* Virtual functions of the entries and the menus: those of the base classes, of the classes of this file ... */
SallyFn fn_80024DA0, fn_80024DA8, fn_80024DB0, fn_80024DB8, fn_80024DC0, fn_80024DC8, fn_80024DD0, fn_80024DD8;
SallyFn fn_80024DE0, fn_80024DFC, fn_80024E18, fn_80024E20, fn_80069B0C, fn_800D568C;
SallyFn fn_80024E40, fn_80024E4C, fn_80024E58, fn_80024E64, fn_80024E70, fn_80024E78, fn_80024E80, fn_80024E90;
SallyFn fn_80024E98, fn_80024EA0, fn_80024EA8, fn_80024EB4, fn_80024EBC, fn_80024EC4, fn_80024EDC, fn_80024EE4;
SallyFn fn_80024EF0, fn_80068EC4, fn_800D4570, fn_800D45A8, fn_800D4A10, fn_800D4CF0, fn_800D4D68;
SallyFn fn_8005F7F4, fn_8005F9DC, fn_8005F9E4, fn_8005FA1C, fn_8005FA24, fn_8005FA2C, fn_8005FA3C, fn_8005FA4C;
SallyFn fn_8005FA60, fn_8005FA68, fn_8005FA6C, fn_8005FA70, fn_8005FBE0, fn_8005FD50, fn_8005FEC0, fn_800601AC;
/* ... and what differs from entry to entry (this file defines the rest of them) */
SallyFn fn_8005D8BC, fn_8005DFD0, fn_8005DA04, fn_8005E460, fn_8005F424;                           /* row, colour */
SallyFn fn_8005DA9C, fn_8005DAE0, fn_8005DB34, fn_8005DB40, fn_8005DB4C, fn_8005DB90, fn_8005DBF0, fn_8005DBFC;
SallyFn fn_8005DC08, fn_8005DD3C, fn_8005DD8C, fn_8005DD98, fn_8005DDA4, fn_8005DDDC, fn_8005DDF0, fn_8005DDFC;
SallyFn fn_8005DE08, fn_8005DE40, fn_8005DEA8, fn_8005DEB4, fn_8005DEC0, fn_8005DEF8, fn_8005DFB8, fn_8005DFC4;
SallyFn fn_8005E118, fn_8005E150, fn_8005E164, fn_8005E170, fn_8005E17C, fn_8005E1B4, fn_8005E1C8, fn_8005E1D4;
SallyFn fn_8005E1E0, fn_8005E22C, fn_8005E278, fn_8005E284, fn_8005E290, fn_8005E394, fn_8005E3A8, fn_8005E3B4;
SallyFn fn_8005E3C0, fn_8005E52C, fn_8005E5CC, fn_8005E5D8, fn_8005E5E4, fn_8005E61C, fn_8005E630, fn_8005E638;
SallyFn fn_8005E644, fn_8005E6E4, fn_8005E754, fn_8005E760, fn_8005E76C, fn_8005E7A4, fn_8005E7B8, fn_8005E7C0;
SallyFn fn_8005E7CC, fn_8005E8B0, fn_8005E8C4, fn_8005E8D0, fn_8005E8DC, fn_8005E9E0, fn_8005EA20, fn_8005EA2C;
SallyFn fn_8005EA38, fn_8005EB3C, fn_8005EB7C, fn_8005EB88, fn_8005EB94, fn_8005EC98, fn_8005ECD8, fn_8005ECE4;
SallyFn fn_8005ECF0, fn_8005EDF4, fn_8005EE34, fn_8005EE40, fn_8005EE4C, fn_8005F0A8, fn_8005F124, fn_8005F130;
SallyFn fn_8005F13C, fn_8005F174, fn_8005F188, fn_8005F194, fn_8005F1A0, fn_8005F304, fn_8005F36C, fn_8005F378;
SallyFn fn_8005F384;
u8 fn_8005F4F0(SallyTalkItem* a);
char* fn_8005F568(void);
const char* fn_8005F574(void);
int fn_8005F580(void);
u8 fn_8005F5B8(void);
char* fn_8005F61C(void);
const char* fn_8005F628(void);
int fn_8005F634(void);
int fn_8005F66C(void);
char* fn_8005F674(void);
const char* fn_8005F680(void);
int fn_8005F68C(void);
u8 fn_8005F6C4(void);
char* fn_8005F724(void);
const char* fn_8005F730(void);
int fn_8005F73C(void);
u8 fn_8005F774(void);
char* fn_8005F7DC(void);
const char* fn_8005F7E8(void);

/* Classes of the entries, last entry first. A class has its own text, help, usability and effect of the A button;
 * the rows of the main menu are drawn by fn_8005D8BC, those of the other menus by fn_8005DFD0. The tables are weak
 * (only inline virtual functions), like those of the menus. */
#define SALLY_ITEM_VT(text, help, usable, draw, effect, colour) { \
    0, 0, \
    fn_80024E18, (MenuFn)text, (MenuFn)help, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, (MenuFn)usable, \
    fn_800D568C, draw, (MenuFn)effect, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0, fn_80024DA8, \
    fn_80024DA0, fn_80069B0C, colour }

/* main menu: end (if no battle follows), start of the battle, save, settings, status, back to the base */
__declspec(weak) MenuItemVt lbl_8037E790 =
    SALLY_ITEM_VT(fn_8005DB40, fn_8005DB34, fn_8005DAE0, fn_8005D8BC, fn_8005DA9C, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037E7E8 =
    SALLY_ITEM_VT(fn_8005DBFC, fn_8005DBF0, fn_8005DB90, fn_8005D8BC, fn_8005DB4C, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037E840 =
    SALLY_ITEM_VT(fn_8005DD98, fn_8005DD8C, fn_8005DD3C, fn_8005D8BC, fn_8005DC08, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037E898 =
    SALLY_ITEM_VT(fn_8005DDFC, fn_8005DDF0, fn_8005DDDC, fn_8005D8BC, fn_8005DDA4, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037E8F0 =
    SALLY_ITEM_VT(fn_8005DEB4, fn_8005DEA8, fn_8005DE40, fn_8005D8BC, fn_8005DE08, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037E948 =
    SALLY_ITEM_VT(fn_8005DFC4, fn_8005DFB8, fn_8005DEF8, fn_8005D8BC, fn_8005DEC0, fn_8005DA04);
/* library: chart of the characters, dictionary, battle results; outfit: library, conversation, supports */
__declspec(weak) MenuItemVt lbl_8037E9A0 =
    SALLY_ITEM_VT(fn_8005E170, fn_8005E164, fn_8005E150, fn_8005DFD0, fn_8005E118, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037E9F8 =
    SALLY_ITEM_VT(fn_8005E1D4, fn_8005E1C8, fn_8005E1B4, fn_8005DFD0, fn_8005E17C, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037EA50 =
    SALLY_ITEM_VT(fn_8005E284, fn_8005E278, fn_8005E22C, fn_8005DFD0, fn_8005E1E0, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037EAA8 =
    SALLY_ITEM_VT(fn_8005E3B4, fn_8005E3A8, fn_8005E394, fn_8005DFD0, fn_8005E290, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037EB00 =
    SALLY_ITEM_VT(fn_8005E5D8, fn_8005E5CC, fn_8005E52C, fn_8005DFD0, fn_8005E3C0, fn_8005E460);
__declspec(weak) MenuItemVt lbl_8037EB58 =
    SALLY_ITEM_VT(fn_8005E638, fn_8005E630, fn_8005E61C, fn_8005DFD0, fn_8005E5E4, fn_8005DA04);
/* training: skills, bonus experience; outfit: training */
__declspec(weak) MenuItemVt lbl_8037EBB0 =
    SALLY_ITEM_VT(fn_8005E760, fn_8005E754, fn_8005E6E4, fn_8005DFD0, fn_8005E644, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037EC08 =
    SALLY_ITEM_VT(fn_8005E7C0, fn_8005E7B8, fn_8005E7A4, fn_8005DFD0, fn_8005E76C, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037EC60 =
    SALLY_ITEM_VT(fn_8005E8D0, fn_8005E8C4, fn_8005E8B0, fn_8005DFD0, fn_8005E7CC, fn_8005DA04);
/* shops: forge, sale, items, weapons; outfit: shops, items */
__declspec(weak) MenuItemVt lbl_8037ECB8 =
    SALLY_ITEM_VT(fn_8005EA2C, fn_8005EA20, fn_8005E9E0, fn_8005DFD0, fn_8005E8DC, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037ED10 =
    SALLY_ITEM_VT(fn_8005EB88, fn_8005EB7C, fn_8005EB3C, fn_8005DFD0, fn_8005EA38, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037ED68 =
    SALLY_ITEM_VT(fn_8005ECE4, fn_8005ECD8, fn_8005EC98, fn_8005DFD0, fn_8005EB94, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037EDC0 =
    SALLY_ITEM_VT(fn_8005EE40, fn_8005EE34, fn_8005EDF4, fn_8005DFD0, fn_8005ECF0, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037EE18 =
    SALLY_ITEM_VT(fn_8005F130, fn_8005F124, fn_8005F0A8, fn_8005DFD0, fn_8005EE4C, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037EE70 =
    SALLY_ITEM_VT(fn_8005F194, fn_8005F188, fn_8005F174, fn_8005DFD0, fn_8005F13C, fn_8005DA04);
/* main menu: outfit, conversation, items, map, positions, units */
__declspec(weak) MenuItemVt lbl_8037EEC8 =
    SALLY_ITEM_VT(fn_8005F378, fn_8005F36C, fn_8005F304, fn_8005D8BC, fn_8005F1A0, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037EF20 =
    SALLY_ITEM_VT(fn_8005F574, fn_8005F568, fn_8005F4F0, fn_8005D8BC, fn_8005F384, fn_8005F424);
__declspec(weak) MenuItemVt lbl_8037EF78 =
    SALLY_ITEM_VT(fn_8005F628, fn_8005F61C, fn_8005F5B8, fn_8005D8BC, fn_8005F580, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037EFD0 =
    SALLY_ITEM_VT(fn_8005F680, fn_8005F674, fn_8005F66C, fn_8005D8BC, fn_8005F634, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037F028 =
    SALLY_ITEM_VT(fn_8005F730, fn_8005F724, fn_8005F6C4, fn_8005D8BC, fn_8005F68C, fn_8005DA04);
__declspec(weak) MenuItemVt lbl_8037F080 =
    SALLY_ITEM_VT(fn_8005F7E8, fn_8005F7DC, fn_8005F774, fn_8005D8BC, fn_8005F73C, fn_8005DA04);

/* Classes of the menus: only the effect of the B button differs, which goes back to the menu before */
#define SALLY_MENU_VT(back) { \
    0, 0, \
    fn_80024EA8, fn_80024EA0, fn_8005FA3C, fn_8005FA6C, fn_8005FA68, fn_8005FA4C, back, fn_800D4570, fn_80024E98, \
    fn_80024E90, fn_8005FA2C, fn_800D4A10, fn_800D4CF0, fn_800D4D68, fn_8005F7F4, fn_80024E80, fn_80024EDC, \
    fn_8005FA24, fn_8005FA1C, fn_80024E78, fn_80024EC4, fn_8005FA60, fn_8005F9E4, fn_8005F9DC, fn_80024EBC, \
    fn_80024EB4, fn_80024E70, fn_80024EF0, fn_80024EE4, fn_80024E64, fn_80024E58, fn_80024E4C, fn_80024E40, \
    fn_800D45A8, fn_80068EC4 }

__declspec(weak) MenuVt lbl_8037F0D8 = SALLY_MENU_VT(fn_8005FA70); /* library */
__declspec(weak) MenuVt lbl_8037F16C = SALLY_MENU_VT(fn_8005FBE0); /* training */
__declspec(weak) MenuVt lbl_8037F200 = SALLY_MENU_VT(fn_8005FD50); /* shops */
__declspec(weak) MenuVt lbl_8037F294 = SALLY_MENU_VT(fn_8005FEC0); /* outfit */
__declspec(weak) MenuVt lbl_8037F328 = SALLY_MENU_VT(fn_800601AC); /* main menu */

/* Strings of the virtual functions of the entries: writable, and in the opposite order of the functions. Ids of the
 * text (MMM_) and of the help (MH_B) of each entry, and what its other functions name. */
char lbl_8037F3BC[] = "MMM_SELSALLY";             /* main menu: units */
char lbl_8037F3CC[] = "MH_BSELSALLY";
char lbl_8037F3DC[] = "MMM_CHDISPOS";             /* positions */
char lbl_8037F3EC[] = "MH_BCHDISPOS";
char lbl_8037F3FC[] = "MMM_VIEWMAP";              /* map */
char lbl_8037F408[] = "MH_BVIEWMAP";
char lbl_8037F418[] = "MMM_ITEM_DISPOS";          /* items */
char lbl_8037F428[] = "MH_BOUTFIT";
char lbl_8037F434[] = "MMM_CONVERSATION";         /* conversation */
char lbl_8037F448[] = "MH_BCONV";
char lbl_8037F454[] = "MH_INFO_NG";
char lbl_8037F460[] = "MMM_OUTFIT";               /* outfit */
char lbl_8037F46C[] = "MH_BOUTFIT";
char lbl_8037F478[] = "MMM_ITEM_DISPOS";          /* outfit: items */
char lbl_8037F488[] = "MH_BOUTFIT";
char lbl_8037F494[] = "MMM_SHOP";                 /* shops */
char lbl_8037F4A0[] = "MH_BSHOP";
char lbl_8037F4AC[] = "FID_DAYNE_S";              /* fn_8005EE4C: faces of the sellers */
char lbl_8037F4B8[] = "FID_CRIMEA_S";
char lbl_8037F4C8[] = "FID_S_TRAIN";
char lbl_8037F4D4[] = "FID_S_ANTIQUE";
char lbl_8037F4E4[] = "FID_S_TOOL";
char lbl_8037F4F0[] = "FID_S_WEAPON";
char lbl_8037F500[] = "EID_ARROW3";               /* and arrows */
char lbl_8037F50C[] = "EID_ARROW1";
char lbl_8037F518[] = "MH_BSHOP_CLOSED";
char lbl_8037F528[] = "MMM_WSHOP";                /* shops: weapons */
char lbl_8037F534[] = "MH_BWSHOP";
char lbl_8037F540[] = "MH_BWSHOP_CLOSED";
char lbl_8037F554[] = "MMM_ISHOP";                /* items */
char lbl_8037F560[] = "MH_BISHOP";
char lbl_8037F56C[] = "MH_BISHOP_CLOSED";
char lbl_8037F580[] = "MMM_SSHOP";                /* sale */
char lbl_8037F58C[] = "MH_BSSHOP";
char lbl_8037F598[] = "MH_BSSHOP_CLOSED";
char lbl_8037F5AC[] = "MMM_FSHOP";                /* forge */
char lbl_8037F5B8[] = "MH_BFSHOP";
char lbl_8037F5C4[] = "MH_BFSHOP_CLOSED";
char lbl_8037F5D8[] = "MMM_EDUCATE";              /* outfit: training */
char lbl_8037F5E4[] = "MH_BGROW";
char lbl_8037F5F0[] = "MMM_ASSIGN_EXP";           /* training: bonus experience; its help is lbl_804CA358 */
char lbl_8037F600[] = "MMM_EDIT_SKL";             /* skills */
char lbl_8037F610[] = "MH_BSKILL";
char lbl_8037F61C[] = "MH_SAL_EDIT_SKILL_NG";
char lbl_8037F634[] = "MMM_BSUPPORT";             /* outfit: supports; its help is lbl_804CA360 */
char lbl_8037F644[] = "MMM_CONVERSATION";         /* conversation */
char lbl_8037F658[] = "MH_BCONV";
char lbl_8037F664[] = "MH_INFO_NG";
char lbl_8037F670[] = "MMM_LIBRARY";              /* library */
char lbl_8037F67C[] = "MH_BLIBRARY";
char lbl_8037F688[] = "MMM_BRESULT";              /* library: battle results */
char lbl_8037F694[] = "MH_BRESULT";
char lbl_8037F6A0[] = "MMM_DICT";                 /* dictionary */
char lbl_8037F6AC[] = "MH_BDICT";
char lbl_8037F6B8[] = "MMM_PCHART";               /* chart of the characters */
char lbl_8037F6C4[] = "MH_BPCHART";
char lbl_8037F6D0[] = "MMM_TOBASE";               /* main menu: back to the base */
char lbl_8037F6DC[] = "MH_BTOBASE";
char lbl_8037F6E8[] = "Opening1";                 /* fn_8005DEF8: hidden if the pack file has no entry of this name */
char lbl_8037F6F4[] = "MMM_SALLYSTAT";            /* status */
char lbl_8037F704[] = "MH_BMJKY";
char lbl_8037F710[] = "MMM_SALLYENV";             /* settings */
char lbl_8037F720[] = "MH_BMENV";
char lbl_8037F72C[] = "MMM_SAVE2";                /* save */
char lbl_8037F738[] = "MH_BSAVE";
char lbl_8037F744[] = "MH_MC_CERTITY_NG";
char lbl_8037F758[] = "MMM_BEGINBTL";             /* start of the battle */
char lbl_8037F768[] = "MH_BEGINBTL";
char lbl_8037F774[] = "MMM_ENDSALLY";             /* end, if no battle follows */
char lbl_8037F784[] = "MH_ENDSALLY";
char lbl_8037F790[] = "MESS_CONFIRM_BACKTO_BASE"; /* fn_8005D368 */

/* ---- .sdata 0x804CA358-0x804CA378: those of 8 bytes or less. The first two bytes of the section (0x804CA350) are
 * the 0 of fn_80059704. ---- */
char lbl_804CA358[] = "MH_BEXP";
char lbl_804CA360[] = "MH_BSUP";
char lbl_804CA368[] = "E_Event"; /* fn_8005E52C: no conversation while an event runs */
char lbl_804CA370[] = "C0407";   /* fn_8005DEF8: no way back to the base in this chapter */

}
#endif

extern "C" u8 fn_8005F4F0(SallyTalkItem* a) {
    int r;
    switch (fn_80083B84(lbl_8037E248)->state40) {
    case 5:
    case 6:
        break;
    default:
        return 3;
    }
    r = fn_802428AC();
    a->talk = r;
    if (r == 0) {
        return 2;
    }
    return lbl_804CB550 == 0x84;
}

extern "C" char* fn_8005F568(void) {
    return lbl_8037F448;
}

extern "C" const char* fn_8005F574(void) {
    return fn_800D0864(lbl_8037F434);
}

extern "C" int fn_8005F580(void) {
    fn_800453B4(&lbl_803CA870, 0x83);
    lbl_804CB550 = 0x83;
    return 5;
}

extern "C" u8 fn_8005F5B8(void) {
    switch (fn_80083B84(lbl_8037E248)->state40) {
    default:
        return 3;
    case 1:
    case 5:
    case 6:
        return lbl_804CB550 == 0x83;
    }
}

extern "C" char* fn_8005F61C(void) {
    return lbl_8037F428;
}

extern "C" const char* fn_8005F628(void) {
    return fn_800D0864(lbl_8037F418);
}

extern "C" int fn_8005F634(void) {
    fn_800453B4(&lbl_803CA870, 0x82);
    lbl_804CB550 = 0x82;
    return 5;
}

extern "C" int fn_8005F66C(void) {
    return 0x3;
}

extern "C" char* fn_8005F674(void) {
    return lbl_8037F408;
}

extern "C" const char* fn_8005F680(void) {
    return fn_800D0864(lbl_8037F3FC);
}

extern "C" int fn_8005F68C(void) {
    fn_800453B4(&lbl_803CA870, 0x81);
    lbl_804CB550 = 0x81;
    return 5;
}

extern "C" u8 fn_8005F6C4(void) {
    switch (fn_80083B84(lbl_8037E248)->state40) {
    default:
        return 3;
    case 1:
    case 2:
    case 3:
    case 6:
        return lbl_804CB550 == 0x81;
    }
}

extern "C" char* fn_8005F724(void) {
    return lbl_8037F3EC;
}

extern "C" const char* fn_8005F730(void) {
    return fn_800D0864(lbl_8037F3DC);
}

extern "C" int fn_8005F73C(void) {
    fn_800453B4(&lbl_803CA870, 0x80);
    lbl_804CB550 = 0x80;
    return 5;
}

extern "C" u8 fn_8005F774(void) {
    switch (fn_80083B84(lbl_8037E248)->state40) {
    default:
        return 3;
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
        return lbl_804CB550 == 0x80;
    }
}

extern "C" char* fn_8005F7DC(void) {
    return lbl_8037F3CC;
}

extern "C" const char* fn_8005F7E8(void) {
    return fn_800D0864(lbl_8037F3BC);
}
