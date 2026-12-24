/* The menu of the galdrar (the songs of a heron), 0x8023FC40-0x8023FD30: the command MMM_GALDR of a unit opens it
 * (fn_8004E73C). It has five entries; their virtual functions and the ids of their texts are in
 * rS_8023FD30/fn_8023FD30.cpp. Names are guesses.
 *
 * fn_8023FC40 opens the menu; the argument is the parent process.
 * fn_8023FC50 (proposed: AnyMenuItemSelectable): returns 1 when some entry's vfunc 0x24 (usability) returns 0 or 1. The
 *   binary passes the entry itself as the second argument (`mr r4,r3`); the entries (fn_8023FD70) ignore it.
 * fn_8023FCC8 is the file's static initialiser (__sinit), written here as the stores the compiler emits. The original is
 *   compiler-generated, from roughly
 *     static ChantEntry chant;  (five such entries)      static MenuItem* list[] = { &chant, ... , 0 };
 *     static GaldrMenu  menu(list);
 *   A menu is built by an inline constructor that calls the one of its base class first (a store of the base table that
 *   is overwritten later), then sets the list and its own table; fn_80052534 builds the same class.
 *
 * The data of these objects is defined here, at its original place: .data 0x80390C90-0x80390E60 and .sbss
 * 0x804CBFA8-0x804CBFC8. */
#include "game/rA_800068A0/menu_vt.h"

typedef unsigned char u8;

/* An entry as fn_8023FC50 calls it, slots by vtable offset */
struct Item {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20();
    virtual u8 v24(Item* self);
};
struct GaldrItem { MenuItemVt* vt; };              /* entry of the menu: no data besides its class pointer */
struct GaldrMenu { GaldrItem** items; void* vt; }; /* zero-terminated list of the entries, class pointer */

extern "C" {
extern u8 lbl_80383F28[]; /* class table of the base class of the menus */
extern u8 lbl_803802CC[]; /* class table of this menu */

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern GaldrItem lbl_804CBFA8, lbl_804CBFAC, lbl_804CBFB0, lbl_804CBFB4, lbl_804CBFB8;
extern GaldrMenu lbl_804CBFC0;
extern GaldrItem* lbl_80390C90[6];
extern MenuItemVt lbl_80390CA8, lbl_80390D00, lbl_80390D58, lbl_80390DB0, lbl_80390E08;
#else

/* Entries and menu, in address order */
GaldrItem lbl_804CBFA8; /* chant */
GaldrItem lbl_804CBFAC; /* bliss */
GaldrItem lbl_804CBFB0; /* sorrow */
GaldrItem lbl_804CBFB4; /* valiant */
GaldrItem lbl_804CBFB8; /* full recovery */
GaldrMenu lbl_804CBFC0;

/* Entries of the menu, from top to bottom */
GaldrItem* lbl_80390C90[] = {
    &lbl_804CBFA8, &lbl_804CBFAC, &lbl_804CBFB0, &lbl_804CBFB4, &lbl_804CBFB8, 0,
};

/* Functions of the class tables. Those of the entries are the ones from 0x8023FD30 on, the others belong to the base
   classes. */
void fn_80024DA0(void);
void fn_80024DA8(void);
void fn_80024DB0(void);
void fn_80024DB8(void);
void fn_80024DC0(void);
void fn_80024DC8(void);
void fn_80024DD0(void);
void fn_80024DD8(void);
void fn_80024DE0(void);
void fn_80024DFC(void);
void fn_80024E18(void);
void fn_80024E20(void);
void fn_80069984(void);
void fn_800699DC(void);
void fn_80069B0C(void);
void fn_800D568C(void);
void fn_8023FD30(void);
void fn_8023FD70(void);
void fn_8023FDE8(void);
void fn_8023FDF4(void);
void fn_8023FE00(void);
void fn_8023FE40(void);
void fn_8023FEB8(void);
void fn_8023FEC4(void);
void fn_8023FED0(void);
void fn_8023FF10(void);
void fn_8023FF88(void);
void fn_8023FF94(void);
void fn_8023FFA0(void);
void fn_8023FFE0(void);
void fn_80240058(void);
void fn_80240064(void);
void fn_80240070(void);
void fn_802400B0(void);
void fn_80240128(void);
void fn_80240134(void);

/* Classes of the entries, last one first: text, help, usability and the effect of the A button are their own. The tables
   are weak (the virtual functions were inline): the code reaches each one by name. */
__declspec(weak) MenuItemVt lbl_80390CA8 = { /* lbl_804CBFB8: full recovery */
    0, 0,
    fn_80024E18, fn_8023FDF4, fn_8023FDE8, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_8023FD70,
    fn_800D568C, fn_800699DC, fn_8023FD30, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
__declspec(weak) MenuItemVt lbl_80390D00 = { /* lbl_804CBFB4: valiant */
    0, 0,
    fn_80024E18, fn_8023FEC4, fn_8023FEB8, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_8023FE40,
    fn_800D568C, fn_800699DC, fn_8023FE00, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
__declspec(weak) MenuItemVt lbl_80390D58 = { /* lbl_804CBFB0: sorrow */
    0, 0,
    fn_80024E18, fn_8023FF94, fn_8023FF88, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_8023FF10,
    fn_800D568C, fn_800699DC, fn_8023FED0, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
__declspec(weak) MenuItemVt lbl_80390DB0 = { /* lbl_804CBFAC: bliss */
    0, 0,
    fn_80024E18, fn_80240064, fn_80240058, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_8023FFE0,
    fn_800D568C, fn_800699DC, fn_8023FFA0, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
__declspec(weak) MenuItemVt lbl_80390E08 = { /* lbl_804CBFA8: chant */
    0, 0,
    fn_80024E18, fn_80240134, fn_80240128, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_802400B0,
    fn_800D568C, fn_800699DC, fn_80240070, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
#endif

void* fn_800D5448(GaldrMenu* menu, void* parent, int layer); /* opens a menu (class MenuDef of rK_800CF8BC/menu.h) */

void fn_8023FC40(void* parent) {
    fn_800D5448(&lbl_804CBFC0, parent, 0);
}

int fn_8023FC50(void) {
    Item** p = (Item**)lbl_80390C90;
    for (; *p != 0; p++) {
        switch ((*p)->v24(*p)) {
        case 0:
        case 1:
            return 1;
        }
    }
    return 0;
}

void fn_8023FCC8(void) {
    lbl_804CBFA8.vt = &lbl_80390E08;
    lbl_804CBFAC.vt = &lbl_80390DB0;
    lbl_804CBFB0.vt = &lbl_80390D58;
    lbl_804CBFB4.vt = &lbl_80390D00;
    lbl_804CBFB8.vt = &lbl_80390CA8;
    lbl_804CBFC0.vt = lbl_80383F28;
    lbl_804CBFC0.items = lbl_80390C90;
    lbl_804CBFC0.vt = lbl_803802CC;
}
}
