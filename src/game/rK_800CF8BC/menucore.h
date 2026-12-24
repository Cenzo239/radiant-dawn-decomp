#ifndef RK_800CF8BC_MENUCORE_H
#define RK_800CF8BC_MENUCORE_H

#include "game/rK_800CF8BC/menu.h"

/* Data of the menu core (one original file, 0x800D4538-0x800D5AF0): the scripts of its two processes, the class table
 * of the base menu class and two variables. Each object is defined at its place in the file: the script of the entries
 * in fn_800D5798.cpp, the others in fn_800D4528.cpp. */

/* Class table of MenuDef (menu.h), the base class of all menus. The slots are named after their offset, as there; the
 * object is the first argument of the functions. Subclasses add a slot (MenuVt of rA_800068A0/menu_vt.h).
 *
 * The functions of the buttons return flags, which fn_800D4FAC carries out: 1 close this menu, 2 close it and its
 * parents, 4, 8 and 0x10 play the sound of v7C, v80 and v84, 0x20 open the help window, 0x40 close it. */
struct MenuDefVt {
    void* rtti; /* always 0 */
    int offset;
    const char* (*v08)(MenuDef*);               /* name of the class */
    int (*v0C)(MenuDef*);                       /* nonzero: opens without a cursor */
    void (*v10)(MenuDef*, MenuProc*);           /* draw the frame */
    void (*v14)(MenuDef*, MenuProc*);           /* the menu opens */
    void (*v18)(MenuDef*, MenuProc*);           /* the menu is deleted */
    void (*v1C)(MenuDef*, MenuProc*);           /* the list of entries has been made */
    u8 (*v20)(MenuDef*, MenuProc*, ItemProc*);  /* button 0x800 */
    u8 (*v24)(MenuDef*, MenuProc*, ItemProc*);  /* button 0x2000 */
    u8 (*v28)(MenuDef*, MenuProc*, ItemProc*);  /* button 0x10, after the entry's own function */
    u8 (*v2C)(MenuDef*, MenuProc*, ItemProc*);  /* button 0x4000 */
    void (*v30)(MenuDef*, MenuProc*);           /* draw the cursor */
    void (*v34)(MenuDef*, MenuProc*);           /* up and down: move the cursor */
    void (*v38)(MenuDef*, MenuProc*);           /* left and right: v3C of the entry */
    void (*v3C)(MenuDef*, MenuProc*);           /* no cursor yet: up or down puts it on the first entry */
    u8 (*v40)(MenuDef*, MenuProc*);             /* the other buttons */
    MenuItem* (*v44)(MenuDef*, int);            /* entry i, 0 after the last one */
    int (*v48)(MenuDef*);                       /* x of the entries */
    int (*v4C)(MenuDef*);                       /* y of the first entry */
    int (*v50)(MenuDef*);                       /* width */
    int (*v54)(MenuDef*);                       /* height, 0: from the number of entries */
    int (*v58)(MenuDef*);                       /* width of an entry */
    int (*v5C)(MenuDef*);                       /* height of an entry */
    s16 (*v60)(MenuDef*);                       /* x */
    s16 (*v64)(MenuDef*);                       /* y */
    int (*v68)(MenuDef*);                       /* frames it takes to open */
    int (*v6C)(MenuDef*);                       /* frames it takes to close */
    f32 (*v70)(MenuDef*);                       /* z */
    const char* (*v74)(MenuDef*);               /* sounds: open, close, choice, cancel, not possible, cursor */
    const char* (*v78)(MenuDef*);
    const char* (*v7C)(MenuDef*);
    const char* (*v80)(MenuDef*);
    const char* (*v84)(MenuDef*);
    const char* (*v88)(MenuDef*);
    void (*v8C)(MenuDef*, MenuProc*);           /* draw the menu */
};

/* A script is a run of command words (opcode in bits 0-11, length in words in bits 12-15) with their operands. The
 * commands of these two:
 *   0x2003 name of the process            0x2004 callback at its end
 *   0x2005 callback of every frame        0x1006 do not run while the parent is blocked
 *   0x200F call                           0x201A call every frame until fn_80083B78
 *   0x1023 stop blocking the parent       0x100B wait until the time in `sleep` is over (forever if none is set)
 *   0      end */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80383ED0[], lbl_80383F10[], lbl_80383F28[];
#else
extern void* lbl_80383ED0[16]; /* E_Menu: a menu (MenuProc) */
extern void* lbl_80383F10[5];  /* E_MenuItem: an entry of a menu (ItemProc), child of the menu */
extern MenuDefVt lbl_80383F28;
#endif
extern u8 lbl_804CB728;  /* flags of the last button (see MenuDefVt); the scripts of other processes test them */
extern int lbl_804CB72C; /* counts the open menus, for fn_800D5A14 and fn_800D5A60 */

#endif
