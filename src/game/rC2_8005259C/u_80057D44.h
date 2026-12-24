#ifndef RC2_U_80057D44_H
#define RC2_U_80057D44_H

/* The data of the deployment screen, "Sally" in the original's names: units, positions, items, shops and so on before
 * a battle, and the same screen where no battle follows (original file 0x800577BC-0x800601E4). fn_8005F4F0.cpp defines
 * it, behind the functions that use it (see there). Standalone (plain C types), so that any file can include it. */
#include "game/rA_800068A0/menu_vt.h"

struct SallyItem { MenuItemVt* vt; };                         /* entry of a menu: no data besides its class pointer */
struct SallyTalkItem { MenuItemVt* vt; unsigned char talk; }; /* "conversation": also whether there is one (its v24) */
struct SallyMenu { SallyItem** items; MenuVt* vt; };          /* menu: zero-terminated list of its entries, class pointer */

/* The entries and the menus are local statics of inline functions in the original: a byte that says whether the object
 * is built, then the object. The constructor of a menu stores the class of its base first (a dead store that stays). */
extern unsigned char lbl_80383F28[]; /* class of the base class of the menus, of another file */
#define LAZY1(built, item, table) if (!built) { built = 1; item.vt = &table; }
#define LAZY2(built, menu, list, table) \
    if (!built) { menu.vt = (MenuVt*)lbl_80383F28; menu.items = list; menu.vt = &table; built = 1; }

/* What the menus do after they open: they create the picture behind the menus if it is not there, and show the help
 * text of the menus */
#define SALLY_TAIL(p) \
    { void* r = fn_800D4228("RID_SALLY_BGMASK"); \
    if (r == 0 || ((s16*)r)[0x14] >= 0) { \
        fn_800D3BCC(fn_800D4188("RID_SALLY_BGMASK", p), 4); \
    } } \
    { const char* s = lbl_804CB554[1]; \
    Spr* q = fn_801E5640(p, -0x1000, 0); \
    if (q) { q->f64 = s; } }

/* Scripts of the processes E_SallyToken and BMapSallyCursorProc */
extern void* lbl_8037E108[5];
extern void* lbl_8037E11C[11];
/* Message ids of the screen: the question when it is left, then the help texts; before a battle, and without one */
extern const char* lbl_8037E1E8[12];
extern const char* lbl_8037E218[12];

/* Library: battle results, dictionary, chart of the characters */
extern signed char lbl_804CB41C, lbl_804CB424, lbl_804CB42C, lbl_804CB434;
extern SallyItem lbl_804CB420, lbl_804CB428, lbl_804CB430;
extern SallyMenu lbl_804CB438;
extern SallyItem* lbl_8037E168[4];
extern MenuItemVt lbl_8037EA50, lbl_8037E9F8, lbl_8037E9A0;
extern MenuVt lbl_8037F0D8;

/* Training: bonus experience, skills */
extern signed char lbl_804CB440, lbl_804CB448, lbl_804CB450;
extern SallyItem lbl_804CB444, lbl_804CB44C;
extern SallyMenu lbl_804CB458;
extern SallyItem* lbl_8037E178[3];
extern MenuItemVt lbl_8037EC08, lbl_8037EBB0;
extern MenuVt lbl_8037F16C;

/* Shops: weapons, items, sale, forge */
extern signed char lbl_804CB460, lbl_804CB468, lbl_804CB470, lbl_804CB478, lbl_804CB480;
extern SallyItem lbl_804CB464, lbl_804CB46C, lbl_804CB474, lbl_804CB47C;
extern SallyMenu lbl_804CB488;
extern SallyItem* lbl_8037E184[5];
extern MenuItemVt lbl_8037EDC0, lbl_8037ED68, lbl_8037ED10, lbl_8037ECB8;
extern MenuVt lbl_8037F200;

/* Outfit: items, shops, training, supports, conversation, library */
extern signed char lbl_804CB490, lbl_804CB498, lbl_804CB4A0, lbl_804CB4A8, lbl_804CB4B0, lbl_804CB4C0, lbl_804CB4C8;
extern SallyItem lbl_804CB494, lbl_804CB49C, lbl_804CB4A4, lbl_804CB4AC, lbl_804CB4C4;
extern SallyTalkItem lbl_804CB4B8;
extern SallyMenu lbl_804CB4D0;
extern SallyItem* lbl_8037E198[7];
extern MenuItemVt lbl_8037EE70, lbl_8037EE18, lbl_8037EC60, lbl_8037EB58, lbl_8037EB00, lbl_8037EAA8;
extern MenuVt lbl_8037F294;

/* Main menu: units, positions, map, items, conversation, outfit, back to the base, status, settings, save, start, end */
extern signed char lbl_804CB4D8, lbl_804CB4E0, lbl_804CB4E8, lbl_804CB4F0, lbl_804CB4F8, lbl_804CB508, lbl_804CB510;
extern signed char lbl_804CB518, lbl_804CB520, lbl_804CB528, lbl_804CB530, lbl_804CB538, lbl_804CB540;
extern SallyItem lbl_804CB4DC, lbl_804CB4E4, lbl_804CB4EC, lbl_804CB4F4, lbl_804CB50C, lbl_804CB514, lbl_804CB51C;
extern SallyItem lbl_804CB524, lbl_804CB52C, lbl_804CB534, lbl_804CB53C;
extern SallyTalkItem lbl_804CB500;
extern SallyMenu lbl_804CB548;
extern SallyItem* lbl_8037E1B4[13];
extern MenuItemVt lbl_8037F080, lbl_8037F028, lbl_8037EFD0, lbl_8037EF78, lbl_8037EF20, lbl_8037EEC8, lbl_8037E948;
extern MenuItemVt lbl_8037E8F0, lbl_8037E898, lbl_8037E840, lbl_8037E7E8, lbl_8037E790;
extern MenuVt lbl_8037F328;

#endif
