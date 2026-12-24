/* The variables of the translation unit of the menu windows, questions and text boxes (0x80068EC4..0x8006C440), defined
   once so that a merged source has one copy, in address order: .sdata 0x804CA388-0x804CA3A0 (the "" after them is a
   literal of fn_8006C304), .sbss 0x804CB570-0x804CB580, .bss 0x803CB7B8-0x803CB860.
   The static initialiser fn_8006C19C constructs the objects of .sbss and .bss; fn_8006BDCC, fn_8006BE30, fn_8006BEA0
   and fn_8006BF64 fill the text lines and open the two boxes. All five reach the ones in .bss through the section base,
   so they are separate objects in this order. The three menus that fn_8006AA70.cpp uses by name carry their DOL labels. */
#ifndef RO_MSGBOX_BSS_H
#define RO_MSGBOX_BSS_H
#include "game/rO_80065D64/types.h"

/* Answer of a question: class table, message id of its text */
struct AskEntry { void* vt; const char* text; };
/* Menu descriptions: item list, vtable, two results of the layout (menu.h), then per-class fields. The menus are
   questions: message id of the question, x of each line of its text */
struct MenuDef10 { void* items; void* vt; s16 cols; s16 rows; const char* text; };
struct MenuDef14 { void* items; void* vt; s16 cols; s16 rows; const char* text; s16 lines[2]; };
struct MenuDef18 { void* items; void* vt; s16 cols; s16 rows; const char* text; s16 lines[4]; };
struct BoxDef { void* items; void* vt; s16 cols; s16 rows; s16 xC; s16 xE; };
/* One line of a text box: vtable (lbl_8037FA70 + 0xC0), text */
struct MsgLine { void* vt; const char* s; };

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
extern s8 lbl_804CA388;
extern s8 lbl_804CA389;
extern char lbl_804CA390[];
extern char lbl_804CA398[];
extern AskEntry lbl_804CB570;
extern AskEntry lbl_804CB578;
extern MenuDef10 lbl_803CB7B8;
extern MenuDef14 lbl_803CB7C8;
extern MenuDef18 lbl_803CB7F0;
}
#define sMenu24 (*(MenuDef14*)((u8*)&lbl_803CB7C8 + 0x14))
#define sLines ((MsgLine*)((u8*)&lbl_803CB7F0 + 0x18))
#define sLineTab ((MsgLine**)((u8*)&lbl_803CB7F0 + 0x38))
#define sBox3 (*(BoxDef*)((u8*)&lbl_803CB7F0 + 0x50))
#define sBox4 (*(BoxDef*)((u8*)&lbl_803CB7F0 + 0x60))
#else
extern "C" {
/* .sdata */
s8 lbl_804CA388 = -1;            /* answer to the last question: -1 none yet, 0 no or cancelled, 1 yes; for a text box
                                    the index of the line. Scripts read it with DialogResult (fn_8006BFE0) */
s8 lbl_804CA389 = -1;            /* entry on which the cursor of the next question starts, -1 the first one. Scripts set
                                    it with DialogSetDefault (fn_8006BFEC) */
char lbl_804CA390[] = "M_ASK_N"; /* message ids of the two answers */
char lbl_804CA398[] = "M_ASK_Y";
/* .sbss */
AskEntry lbl_804CB570;           /* yes */
AskEntry lbl_804CB578;           /* no */
}
extern "C" { MenuDef10 lbl_803CB7B8; MenuDef14 lbl_803CB7C8; }      /* +0x00, +0x10 */
static MenuDef14 sMenu24;                                           /* +0x24 */
extern "C" { MenuDef18 lbl_803CB7F0; }                              /* +0x38 */
static MsgLine sLines[4];                                           /* +0x50 */
static MsgLine* sLineTab[6];                                        /* +0x70 */
static BoxDef sBox3;                                                /* +0x88, two or three lines */
static BoxDef sBox4;                                                /* +0x98, four lines */
#endif
#endif
