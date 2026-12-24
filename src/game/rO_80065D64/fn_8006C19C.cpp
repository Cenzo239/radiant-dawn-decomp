/* Static initialiser of the choice/text box unit (fn_8006AA70.cpp), written by hand: the two answers, four questions
   and two text boxes. The constructors are inlines that store the vtables directly. The variables are in msgbox_bss.h.

   The .data of the translation unit is defined here in address order, 0x8037FA70-0x80380660: the list of the answers,
   then the class tables of all the menus and entries whose virtual functions are in the unit, last class first. The
   structs are the ones of menu_vt.h. The initialiser reaches the list and the tables of its boxes and questions through
   the section base, but four tables by name (lbl_8037FA80, lbl_8037FAD8, lbl_8037FF08, lbl_8037FF60): those are weak.
   Tables with other labels are for menus of other units (fn_8004B870, fn_80025A74, fn_80052534, fn_8023FCC8); static
   ones that no code here uses are base classes, whose stores die in the constructors.
   After the tables come the sound and class names that the inline functions of the base classes return. The last string
   of the original file, lbl_80380660 (0x18, the placeholder help text of the base class of the entries), is not defined
   in C.
   Pools: "...data.0" is lbl_8037FA70, "...bss.0" is lbl_803CB7B8. */
#include "game/rO_80065D64/msgbox_bss.h"
#include "game/rA_800068A0/menu_vt.h"
#pragma use_lmw_stmw on

struct PV { void* p; void* vt; };          /* a menu: entries, then vtable */

extern "C" {
void fn_8028BFD8(void*, void*, void*, u32, u32);   /* __construct_array */
void fn_8006C2D0(void*);
extern u8 lbl_80383F28[];                  /* class table of the base class of all menus */

/* virtual functions of the menus */
void fn_80024E40(void); void fn_80024E4C(void); void fn_80024E58(void); void fn_80024E64(void);
void fn_80024E70(void); void fn_80024E78(void); void fn_80024E80(void); void fn_80024E90(void);
void fn_80024E98(void); void fn_80024EA0(void); void fn_80024EA8(void); void fn_80024EB4(void);
void fn_80024EBC(void); void fn_80024EC4(void); void fn_80024ED4(void); void fn_80024EDC(void);
void fn_80024EE4(void); void fn_80024EF0(void);
void fn_80051E84(void); void fn_80051E8C(void); void fn_80051E94(void); void fn_80051E9C(void);
void fn_80051EA4(void); void fn_80051EAC(void); void fn_80051EB4(void); void fn_80051EBC(void);
void fn_80051EC4(void); void fn_80051EC8(void); void fn_80051ED0(void); void fn_80051EDC(void);
void fn_80051EE8(void); void fn_80051EF4(void); void fn_80051EFC(void); void fn_80051F04(void);
void fn_80051F0C(void); void fn_80051F14(void); void fn_80051F4C(void); void fn_80051F84(void);
void fn_80051F8C(void); void fn_80051F94(void); void fn_80051F9C(void); void fn_80051FA4(void);
void fn_80051FAC(void); void fn_80051FB4(void); void fn_80051FBC(void); void fn_80051FC4(void);
void fn_80051FCC(void); void fn_80051FD4(void); void fn_80051FDC(void); void fn_80051FE4(void);
void fn_80068E0C(void); void fn_80068E5C(void); void fn_80068E84(void); void fn_80068EC4(void);
void fn_80068FEC(void);
void fn_80069140(void); void fn_80069220(void); void fn_80069428(void); void fn_80069834(void);
void fn_80069838(void); void fn_80069B44(void); void fn_80069B78(void); void fn_80069B7C(void);
void fn_8006A128(void); void fn_8006A138(void); void fn_8006A13C(void); void fn_8006A230(void);
void fn_8006A240(void); void fn_8006A7EC(void); void fn_8006A834(void); void fn_8006A950(void);
void fn_8006AA70(void); void fn_8006ABFC(void); void fn_8006AD0C(void); void fn_8006AD14(void);
void fn_8006AD24(void); void fn_8006B0D4(void); void fn_8006B1C8(void); void fn_8006B418(void);
void fn_8006B528(void); void fn_8006B73C(void); void fn_8006B870(void); void fn_8006B9CC(void);
void fn_8006BA04(void); void fn_8006BB84(void); void fn_8006BB88(void); void fn_8006BB90(void);
void fn_8006BFF4(void); void fn_8006C028(void); void fn_8006C2FC(void); void fn_8006C304(void);
void fn_8006C30C(void); void fn_8006C314(void); void fn_8006C31C(void); void fn_8006C324(void);
void fn_8006C33C(void); void fn_8006C344(void); void fn_8006C34C(void); void fn_8006C354(void);
void fn_8006C35C(void); void fn_8006C380(void); void fn_8006C3B8(void); void fn_8006C3F0(void);
void fn_8006C3F8(void); void fn_8006C400(void); void fn_8006C408(void); void fn_8006C410(void);
void fn_8006C418(void); void fn_8006C420(void); void fn_8006C428(void); void fn_8006C430(void);
void fn_8006C438(void);
void fn_800D4538(void); void fn_800D4570(void); void fn_800D45A8(void); void fn_800D4A10(void);
void fn_800D4CF0(void); void fn_800D4D68(void); void fn_800D4DFC(void);

/* virtual functions of the entries */
void fn_80024DA0(void); void fn_80024DA8(void); void fn_80024DB0(void); void fn_80024DB8(void);
void fn_80024DC0(void); void fn_80024DC8(void); void fn_80024DD0(void); void fn_80024DD8(void);
void fn_80024DE0(void); void fn_80024DF0(void); void fn_80024DFC(void); void fn_80024E0C(void);
void fn_80024E18(void); void fn_80024E20(void); void fn_80024E38(void);
void fn_80051FEC(void);
void fn_80069984(void); void fn_800699DC(void); void fn_80069B0C(void);
void fn_8006A144(void); void fn_8006A19C(void); void fn_8006A210(void); void fn_8006A648(void);
void fn_8006A6D8(void); void fn_8006A70C(void); void fn_8006A7C8(void);
void fn_8006AF20(void); void fn_8006AF38(void);
void fn_8006BC10(void); void fn_8006BC34(void); void fn_8006BC5C(void);
void fn_8006C17C(void); void fn_8006C18C(void); void fn_8006C32C(void); void fn_8006C334(void);
void fn_800D5684(void); void fn_800D568C(void);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern AskEntry* lbl_8037FA70[4];
extern MenuItemVt lbl_8037FA80, lbl_8037FAD8, lbl_8037FF08;
extern MenuVt lbl_8037FF60;
#define sBox4Vt (*(MenuVt*)((u8*)lbl_8037FA70 + 0x118))
#define sBox3Vt (*(MenuVt*)((u8*)lbl_8037FA70 + 0x1AC))
#define sAskTutorialVt (*(MenuVt*)((u8*)lbl_8037FA70 + 0x2DC))
#define sAskCenteredVt (*(MenuVt*)((u8*)lbl_8037FA70 + 0x370))
#define sAskLinesVt (*(MenuVt*)((u8*)lbl_8037FA70 + 0x404))
#else
/* The answers of a question, up to a zero */
AskEntry* lbl_8037FA70[] = { &lbl_804CB570, &lbl_804CB578, 0 };

/* no: the answer is 0 */
__declspec(weak) MenuItemVt lbl_8037FA80 = {   /* +0x010 */
    0, 0, fn_80024E18, fn_8006C334, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8006AF20, fn_8006AF38, fn_8006C17C, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* yes: the answer is 1 */
__declspec(weak) MenuItemVt lbl_8037FAD8 = {   /* +0x068 */
    0, 0, fn_80024E18, fn_8006C334, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8006AF20, fn_8006AF38, fn_8006C18C, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* A line of a text box (sLines): the answer is its index. Their constructor fn_8006C2D0 sets it as lbl_8037FA70 + 0xC0 */
static MenuItemVt sLineVt = {   /* +0x0C0 */
    0, 0, fn_80024E18, fn_8006C32C, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8006AF20, fn_8006BC5C, fn_8006BC10, fn_80024DD0, fn_8006BC34, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};

/* The text box of four lines, sBox4: its frame has a height of its own */
static MenuVt sBox4Vt = {   /* +0x118 */
    0, 0, fn_80024EA8, fn_80024EA0, fn_8006BB90, fn_80068E0C, fn_8006A7EC, fn_8006B870,
    fn_8006BB88, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006BA04, fn_8006BB84, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_8006C344, fn_8006C33C, fn_80051F04, fn_8006C324, fn_80024EC4, fn_80051EC8,
    fn_80051F4C, fn_8006C34C, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* The text box of two or three lines, sBox3 */
static MenuVt sBox3Vt = {   /* +0x1AC */
    0, 0, fn_80024EA8, fn_80024EA0, fn_8006B9CC, fn_80068E0C, fn_8006A7EC, fn_8006B870,
    fn_8006BB88, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006BA04, fn_8006BB84, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_8006C344, fn_8006C33C, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
    fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* Base class of the questions of two lines, each with its own message: the last two functions are the text of the second
   one and its distance from the first */
static MenuVt9C sAskTwoVt = {   /* +0x240 */
    {
        0, 0, fn_80024EA8, fn_80024EA0, fn_8006AD24, fn_80068E0C, fn_8006A7EC, fn_8006A834,
        fn_8006AD14, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
        fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051F84, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
        fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
        fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
    },
    fn_8006C304, fn_80051FBC,
};
/* The question of the tutorial, lbl_803CB7F0 (script: DialogTutorial): a larger box in the middle of the screen, every
   line centered. It fades in and out; the others grow (fn_80068EC4) */
static MenuVt sAskTutorialVt = {   /* +0x2DC */
    0, 0, fn_8006C30C, fn_80024EA0, fn_8006B528, fn_80068E0C, fn_8006A7EC, fn_8006B418,
    fn_8006AD14, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_8006C35C, fn_8006C3F0, fn_8006C31C, fn_8006C354, fn_80024EC4, fn_80051EC8,
    fn_8006C3B8, fn_8006C380, fn_8006C400, fn_8006C3F8, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_8006B73C,
};
/* The same box, but it grows like the others: sMenu24. No code opens it */
static MenuVt sAskCenteredVt = {   /* +0x370 */
    0, 0, fn_8006C30C, fn_80024EA0, fn_8006B528, fn_80068E0C, fn_8006A7EC, fn_8006B418,
    fn_8006AD14, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_8006C35C, fn_8006C408, fn_8006C31C, fn_8006C354, fn_80024EC4, fn_80051EC8,
    fn_8006C3B8, fn_8006C380, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* A question of several lines, lbl_803CB7C8: the block of text is centered, its lines start at the same x */
static MenuVt sAskLinesVt = {   /* +0x404 */
    0, 0, fn_8006C30C, fn_80024EA0, fn_8006B1C8, fn_80068E0C, fn_8006A7EC, fn_8006B0D4,
    fn_8006AD14, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_8006C314, fn_80051FC4, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
    fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};

/* Base class of the answers yes and no: their text is a message */
__declspec(weak) MenuItemVt lbl_8037FF08 = {   /* +0x498 */
    0, 0, fn_80024E18, fn_8006C334, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8006AF20, fn_8006AF38, fn_80024E38, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* The question of one line, lbl_803CB7B8 (script: Dialog) */
__declspec(weak) MenuVt lbl_8037FF60 = {   /* +0x4F0 */
    0, 0, fn_8006C30C, fn_80024EA0, fn_8006A950, fn_80068E0C, fn_8006A7EC, fn_8006A834,
    fn_8006AD14, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051FC4, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
    fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};

/* Base class of the answers of all questions: centered text, and the cursor starts on the answer lbl_804CA389 */
static MenuItemVt sAnswerVt = {   /* 0x8037FFF8 */
    0, 0, fn_80024E18, fn_80024E0C, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_8006AF20, fn_8006AF38, fn_80024E38, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* Base class of the questions */
MenuVt lbl_80380050 = {
    0, 0, fn_80024EA8, fn_80024EA0, fn_8006A950, fn_80068E0C, fn_8006A7EC, fn_8006A834,
    fn_8006AD14, fn_8006AD0C, fn_80024E98, fn_80024E90, fn_8006AA70, fn_8006ABFC, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051F0C, fn_80051FC4, fn_80051F04, fn_80051EFC, fn_80024EC4, fn_80051EC8,
    fn_80051F4C, fn_80051F14, fn_80024EBC, fn_80024EB4, fn_80051EF4, fn_80051EE8, fn_80051EDC, fn_80051ED0,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* An entry that is a skill of the unit. The last two functions: skill i of the unit, skill of the entry */
static MenuItemVt60 sSkillEntryVt = {   /* 0x803800E8 */
    {
        0, 0, fn_80024E18, fn_80024E0C, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_8006A6D8,
        fn_80024DD8, fn_800D5684, fn_800D568C, fn_8006A648, fn_80024E38, fn_80024DD0, fn_80024DC8, fn_80024DC0,
        fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
    },
    fn_8006A70C, fn_8006A7C8,
};
/* The skills of the unit, next to its panel */
static MenuVt sSkillMenuVt = {   /* 0x80380148 */
    0, 0, fn_80024EA8, fn_80024EA0, fn_8006A240, fn_8006A230, fn_80051EC4, fn_80068E5C,
    fn_800D4538, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_800D4A10, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051EBC, fn_80051EB4, fn_80051EAC, fn_80024E78, fn_80024EC4, fn_80051EA4,
    fn_80051E9C, fn_80051E94, fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80051E8C, fn_80051E84, fn_80024E64,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* An entry that is an item of the unit: the cursor on it shows the battle with it */
static MenuItemVt sItemEntryVt = {   /* 0x803801E0 */
    0, 0, fn_80024E18, fn_80024E0C, fn_80051FEC, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_800D568C, fn_8006A19C, fn_80024E38, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_8006A144, fn_80024DA8, fn_8006A210, fn_80069B0C, fn_80069984,
};
/* The items of the unit, next to its panel with the battle stats */
MenuVt lbl_80380238 = {
    0, 0, fn_80024EA8, fn_80024EA0, fn_8006A13C, fn_8006A128, fn_8006A138, fn_80068E5C,
    fn_800D4538, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_800D4A10, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80051FB4, fn_80051FAC, fn_80051FA4, fn_80024E78, fn_80024EC4, fn_80051F9C,
    fn_80051F94, fn_80051F8C, fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80051E8C, fn_80051E84, fn_80024E64,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* The menus lbl_804CB410 (fn_80052534) and lbl_804CBFC0 (fn_8023FCC8), at the right of the screen, with their own cancel
   button (fn_8006BFF4) */
MenuVt lbl_803802CC = {
    0, 0, fn_80024EA8, fn_80024EA0, fn_8006C028, fn_80068E0C, fn_80068E84, fn_80068E5C,
    fn_8006BFF4, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_800D4A10, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80024EDC, fn_80051FDC, fn_80024ED4, fn_80024E78, fn_80024EC4, fn_80051EC8,
    fn_8006C418, fn_8006C410, fn_80024EBC, fn_80024EB4, fn_8006C420, fn_80051E8C, fn_80051E84, fn_80024E64,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* The menu of the map (fn_80025A74) */
MenuVt lbl_80380360 = {
    0, 0, fn_80024EA8, fn_80024EA0, fn_80069B7C, fn_80069B44, fn_80069B78, fn_80068E5C,
    fn_800D4538, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_800D4A10, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80024EDC, fn_8006C438, fn_8006C2FC, fn_80024E78, fn_80024EC4, fn_80051EC8,
    fn_8006C430, fn_8006C428, fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80024EF0, fn_80024EE4, fn_80024E64,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* Base class of the commands of the map: centered text */
static MenuItemVt sCommandVt = {   /* 0x803803F8 */
    0, 0, fn_80024E18, fn_80024E0C, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0,
    fn_80024DD8, fn_800D5684, fn_800D568C, fn_800699DC, fn_80024E38, fn_80024DD0, fn_80024DC8, fn_80024DC0,
    fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
/* Base class of the commands menu of a unit: more than ten entries make two columns, with a cursor that moves in both
   directions */
static MenuVt sCommandMenuVt = {   /* 0x80380450 */
    0, 0, fn_80024EA8, fn_80024EA0, fn_80069838, fn_80068E0C, fn_80068E84, fn_80069220,
    fn_800D4538, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_80069428, fn_80069834, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80024EDC, fn_80051FDC, fn_80024ED4, fn_80024E78, fn_80051FE4, fn_80051EC8,
    fn_80051FD4, fn_80051FCC, fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80051E8C, fn_80051E84, fn_80024E64,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};
/* Base class of the menus in a plain window */
MenuVt lbl_803804E4 = {
    0, 0, fn_80024EA8, fn_80024EA0, fn_80068FEC, fn_80068E0C, fn_80068E84, fn_80068E5C,
    fn_800D4538, fn_800D4570, fn_80024E98, fn_80024E90, fn_80069140, fn_800D4A10, fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC, fn_80024E80, fn_80024EDC, fn_80051FDC, fn_80024ED4, fn_80024E78, fn_80024EC4, fn_80051EC8,
    fn_80051FD4, fn_80051FCC, fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80051E8C, fn_80051E84, fn_80024E64,
    fn_80024E58, fn_80024E4C, fn_80024E40, fn_800D45A8, fn_80068EC4,
};

/* Strings of the inline virtual functions of the base classes. The game keeps one copy of those functions, in the first
   file that uses them and with that file's strings, so nothing refers to these */
static char sSfxAskOpen[] = "SFX_SYS_ATT_WINDOW_OPEN1";   /* questions: open, close, choice (fn_80051ED0..fn_80051EE8) */
static char sSfxAskClose[] = "SFX_SYS_ATT_WINDOW_CLOSE1";
static char sSfxAskChoice[] = "SFX_SYS_SELECT3";
static char sSfxOpen[] = "SFX_SYS_WINDOW_OPEN1";          /* all menus: open, close (fn_80024EF0, fn_80024EE4) */
static char sSfxClose[] = "SFX_SYS_WINDOW_CLOSE1";
static char sMenuName[] = "DefaultMenu";                  /* name of the class (fn_80024EA8) */
static char sSfxChoice[] = "SFX_SYS_SELECT1";             /* choice, cancel, not possible, cursor (fn_80024E40..fn_80024E64) */
static char sSfxCancel[] = "SFX_SYS_CANCEL1";
static char sSfxMiss[] = "SFX_SYS_MISS1";
static char sSfxCursor[] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
static char sEntryName[] = "DefaultMenuItem";             /* text of an entry whose class has none (fn_80024E0C) */
#endif

static inline void AskEntryBase(AskEntry* t) {
    t->vt = &lbl_8037FF08;
}
static inline void AskEntryCtor(AskEntry* t, const char* text, MenuItemVt* vt) {
    AskEntryBase(t);
    t->text = text;
    t->vt = vt;
}
static inline void MenuBaseCtor(PV* t) {
    t->vt = lbl_80383F28;
}
static inline void MenuCtor(PV* t, AskEntry** list, MenuVt* vt) {
    MenuBaseCtor(t);
    t->p = list;
    t->vt = vt;
}
static inline void BoxCtor1(BoxDef* t, MsgLine** tab, s16 a, s16 b) {
    MenuBaseCtor((PV*)t);
    t->items = tab;
    t->vt = &sBox3Vt;
    t->xC = a;
    t->xE = b;
}
static inline void BoxCtor2(BoxDef* t, MsgLine** tab, s16 a, s16 b) {
    MenuBaseCtor((PV*)t);
    t->items = tab;
    t->xC = a;
    t->xE = b;
    t->vt = &sBox4Vt;
}

void fn_8006C19C(void) {
    AskEntryCtor(&lbl_804CB570, lbl_804CA398, &lbl_8037FAD8);
    AskEntryCtor(&lbl_804CB578, lbl_804CA390, &lbl_8037FA80);
    lbl_803CB7B8.vt = lbl_80383F28;
    lbl_803CB7B8.items = lbl_8037FA70;
    lbl_803CB7B8.vt = &lbl_8037FF60;
    MenuCtor((PV*)&lbl_803CB7C8, lbl_8037FA70, &sAskLinesVt);
    MenuCtor((PV*)&sMenu24, lbl_8037FA70, &sAskCenteredVt);
    MenuCtor((PV*)&lbl_803CB7F0, lbl_8037FA70, &sAskTutorialVt);
    fn_8028BFD8(sLines, fn_8006C2D0, 0, 8, 4);
    BoxCtor1(&sBox3, sLineTab, 0, 0x46);
    BoxCtor2(&sBox4, sLineTab, 0, 0x46);
}
}
