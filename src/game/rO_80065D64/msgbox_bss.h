/* The .bss of the choice/text box translation unit (0xA8 bytes at lbl_803CB7B8), defined once so that a merged source
   has one copy. The static initialiser fn_8006C19C constructs these objects; fn_8006BDCC, fn_8006BE30, fn_8006BEA0
   and fn_8006BF64 fill the text lines and open the two boxes. All five reach them through the section base, so they
   are separate objects in this order. The three menus that fn_8006AA70.cpp uses by name carry their DOL labels. */
#ifndef RO_MSGBOX_BSS_H
#define RO_MSGBOX_BSS_H
#include "game/rO_80065D64/types.h"

/* Menu descriptions: item list, vtable, then per-class fields */
struct MenuDef10 { void* items; void* vt; u32 x8[2]; };
struct MenuDef14 { void* items; void* vt; u32 x8[3]; };
struct MenuDef18 { void* items; void* vt; u32 x8[4]; };
struct BoxDef { void* items; void* vt; u8 pad8[4]; s16 xC; s16 xE; };
/* One line of a text box: vtable (lbl_8037FA70 + 0xC0), text */
struct MsgLine { void* vt; const char* s; };

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" { extern MenuDef10 lbl_803CB7B8; extern MenuDef14 lbl_803CB7C8; extern MenuDef18 lbl_803CB7F0; }
#define sMenu24 (*(MenuDef14*)((u8*)&lbl_803CB7C8 + 0x14))
#define sLines ((MsgLine*)((u8*)&lbl_803CB7F0 + 0x18))
#define sLineTab ((MsgLine**)((u8*)&lbl_803CB7F0 + 0x38))
#define sBox3 (*(BoxDef*)((u8*)&lbl_803CB7F0 + 0x50))
#define sBox4 (*(BoxDef*)((u8*)&lbl_803CB7F0 + 0x60))
#else
extern "C" { MenuDef10 lbl_803CB7B8; MenuDef14 lbl_803CB7C8; }      /* +0x00, +0x10 */
static MenuDef14 sMenu24;                                           /* +0x24 */
extern "C" { MenuDef18 lbl_803CB7F0; }                              /* +0x38 */
static MsgLine sLines[4];                                           /* +0x50 */
static MsgLine* sLineTab[6];                                        /* +0x70 */
static BoxDef sBox3;                                                /* +0x88, two or three lines */
static BoxDef sBox4;                                                /* +0x98, four lines */
#endif
#endif
