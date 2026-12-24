#ifndef RA_MENU_VT_H
#define RA_MENU_VT_H

/* Class tables of the menu classes, typed slot by slot. The classes are MenuDef (a menu, class pointer at +4) and
 * MenuItem (one entry of a menu, class pointer at +0) of rK_800CF8BC/menu.h, which calls them from the menu core
 * (fn_800D4528.cpp).
 *
 * A table starts with two zero words (no RTTI) and then holds the virtual functions. A slot is named after its offset in
 * the table, as in rK_800CF8BC/menu.h. These structs are for units whose virtual functions are still fn_ functions: a
 * class table there is an initialiser of one of them with the real functions. A class with only inline virtual functions
 * has a weak table (__declspec(weak)): the original then reaches it by name, never through the section base. */

typedef void (*MenuFn)(void);

/* Entry of a menu, 0x58 bytes */
typedef struct MenuItemVt {
    void* rtti;
    int offset;
    MenuFn v08; /* plain name ("N/A") */
    MenuFn v0C; /* text: message id MMM_* */
    MenuFn v10; /* help text: message id MH_* */
    MenuFn v14; /* v08, v0C and v10 for an entry on screen; they call the plain ones */
    MenuFn v18;
    MenuFn v1C;
    MenuFn v20;
    MenuFn v24; /* usability: 0 usable, 1 special, 2 greyed, 3 hidden */
    MenuFn v28; /* usability of entry i of the list; calls v24 */
    MenuFn v2C; /* draw */
    MenuFn v30; /* effect of the A button; returns menu flags */
    MenuFn v34; /* effects of the other buttons */
    MenuFn v38;
    MenuFn v3C;
    MenuFn v40; /* no button pressed */
    MenuFn v44; /* the cursor enters the entry */
    MenuFn v48; /* the cursor leaves the entry */
    MenuFn v4C; /* second line of the help window */
    MenuFn v50;
    MenuFn v54; /* text colour */
} MenuItemVt;

/* Entries whose class adds one, two or three virtual functions */
typedef struct MenuItemVt5C {
    MenuItemVt item;
    MenuFn v58;
} MenuItemVt5C;

typedef struct MenuItemVt60 {
    MenuItemVt item;
    MenuFn v58;
    MenuFn v5C;
} MenuItemVt60;

typedef struct MenuItemVt64 {
    MenuItemVt item;
    MenuFn v58;
    MenuFn v5C;
    MenuFn v60;
} MenuItemVt64;

/* Menu, 0x94 bytes */
typedef struct MenuVt {
    void* rtti;
    int offset;
    MenuFn v08; /* class name ("DefaultMenu") */
    MenuFn v0C;
    MenuFn v10; /* set up drawing */
    MenuFn v14; /* the menu opens */
    MenuFn v18; /* the menu is deleted */
    MenuFn v1C; /* place the menu, once its size is known */
    MenuFn v20; /* effects of the buttons that belong to the menu; they return menu flags */
    MenuFn v24;
    MenuFn v28;
    MenuFn v2C;
    MenuFn v30; /* draw the frame */
    MenuFn v34;
    MenuFn v38;
    MenuFn v3C;
    MenuFn v40; /* input; returns menu flags */
    MenuFn v44; /* entry i of the list */
    MenuFn v48; /* x of the entries */
    MenuFn v4C; /* y of the first entry */
    MenuFn v50; /* width */
    MenuFn v54; /* height, 0: from the number of entries */
    MenuFn v58; /* width of an entry */
    MenuFn v5C; /* height of an entry */
    MenuFn v60; /* x */
    MenuFn v64; /* y */
    MenuFn v68; /* frames it takes to open */
    MenuFn v6C; /* frames it takes to close */
    MenuFn v70; /* z */
    MenuFn v74; /* sounds: open, close, select, cancel, not possible, cursor */
    MenuFn v78;
    MenuFn v7C;
    MenuFn v80;
    MenuFn v84;
    MenuFn v88;
    MenuFn v8C; /* draw */
    MenuFn v90;
} MenuVt;

/* Menus whose class adds two virtual functions */
typedef struct MenuVt9C {
    MenuVt menu;
    MenuFn v94;
    MenuFn v98;
} MenuVt9C;

#endif
