/* fn_80025A74: static initialiser (__sinit) of the menu of the map, which the player phase opens (fn_80052B64), and of a
   second menu with the single entry "Reset". Exact; the names are guesses. It is written as plain stores; the original is
   compiler-generated, from roughly

       static UnitsEntry units;  (five such entries)      static MenuItem* list[] = { &units, ... , 0 };
       static MapMenu    menu(list);
       static ResetEntry reset;                           static MenuItem* resetList[] = { &reset, 0 };
       static MapMenu    resetMenu(resetList);

   A menu is built by an inline constructor that calls the one of its base class first (a store of the base table that is
   overwritten later), then sets the list and its own table.

   The data of these objects is defined here, at its original place: .data 0x80379048-0x80379288, .sdata
   0x804CA068-0x804CA070 and .sbss 0x804CB148-0x804CB178. The strings of the entries are in fn_80025B0C.c. */
#include "game/rA_800068A0/types.h"
#include "game/rA_800068A0/menu_vt.h"

struct MapMenuItem { MenuItemVt* vt; };                 /* entry of the menu: no data besides its class pointer */
struct MapMenu { MapMenuItem** items; void* vt; };      /* zero-terminated list of the entries, class pointer */

extern "C" {
extern u8 lbl_80383F28[]; /* class table of the base class of the menus */
extern u8 lbl_80380360[]; /* class table of the two menus */

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern MapMenuItem lbl_804CB148, lbl_804CB14C, lbl_804CB150, lbl_804CB154, lbl_804CB158, lbl_804CB168;
extern MapMenu lbl_804CB160, lbl_804CB170;
extern MapMenuItem* lbl_80379060[6];
extern MapMenuItem* lbl_804CA068[2];
extern MenuItemVt lbl_80379078, lbl_803790D0, lbl_80379128, lbl_80379180, lbl_803791D8, lbl_80379230;
#else

/* Entries and menus, in address order */
MapMenuItem lbl_804CB148; /* units */
MapMenuItem lbl_804CB14C; /* guide */
MapMenuItem lbl_804CB150; /* suspend */
MapMenuItem lbl_804CB154; /* settings */
MapMenuItem lbl_804CB158; /* end of the turn */
MapMenu lbl_804CB160;     /* the menu of the map, opened by fn_80025A08 */
MapMenuItem lbl_804CB168; /* reset */
MapMenu lbl_804CB170;     /* no code opens it */

/* Process script of the entry "suspend", started by fn_80025CC8: opens a yes/no menu and, if the answer is yes, starts the
   process that saves (lbl_80378F80). Commands: 0x200F call, 0x100A wait one frame. */
void fn_80025950(void*);
void fn_80025990(void);
void* lbl_80379048[] = {
    (void*)0x200F, (void*)fn_80025950,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80025990,
    0,
};

/* Entries of the menu of the map, from top to bottom */
MapMenuItem* lbl_80379060[] = {
    &lbl_804CB148, &lbl_804CB14C, &lbl_804CB154, &lbl_804CB150, &lbl_804CB158, 0,
};

/* Functions of the class tables. Those of the entries are the ones from 0x80025B0C on, the others belong to the base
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
void fn_80024DF0(void);
void fn_80024DFC(void);
void fn_80024E18(void);
void fn_80024E20(void);
void fn_80025B0C(void);
void fn_80025B60(void);
void fn_80025B68(void);
void fn_80025BA0(void);
void fn_80025BD0(void);
void fn_80025BDC(void);
void fn_80025BE8(void);
void fn_80025C20(void);
void fn_80025C50(void);
void fn_80025C5C(void);
void fn_80025C64(void);
void fn_80025CC8(void);
void fn_80025D78(void);
void fn_80025DE0(void);
void fn_80025E48(void);
void fn_80025EA4(void);
void fn_80025EE8(void);
void fn_80025EF4(void);
void fn_80025EFC(void);
void fn_80025F34(void);
void fn_80025F70(void);
void fn_80025F7C(void);
void fn_80069984(void);
void fn_800699DC(void);
void fn_80069B0C(void);
void fn_800D5684(void);
void fn_800D568C(void);

/* Classes of the entries, last one first: text, help, usability and the effect of the A button are their own. The tables
   are weak (the virtual functions were inline): the code reaches each one by name. */
__declspec(weak) MenuItemVt lbl_80379078 = { /* lbl_804CB168: reset */
    0, 0,
    fn_80024E18, fn_80025B60, fn_80024DF0, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_800D5684,
    fn_800D568C, fn_800699DC, fn_80025B0C, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
__declspec(weak) MenuItemVt lbl_803790D0 = { /* lbl_804CB158: end of the turn */
    0, 0,
    fn_80024E18, fn_80025BDC, fn_80025BD0, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_80025B68,
    fn_800D568C, fn_800699DC, fn_80025BA0, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
__declspec(weak) MenuItemVt lbl_80379128 = { /* lbl_804CB154: settings */
    0, 0,
    fn_80024E18, fn_80025C5C, fn_80025C50, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_80025BE8,
    fn_800D568C, fn_800699DC, fn_80025C20, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
__declspec(weak) MenuItemVt lbl_80379180 = { /* lbl_804CB150: suspend */
    0, 0,
    fn_80024E18, fn_80025DE0, fn_80025D78, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_80025C64,
    fn_800D568C, fn_800699DC, fn_80025CC8, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
__declspec(weak) MenuItemVt lbl_803791D8 = { /* lbl_804CB14C: guide */
    0, 0,
    fn_80024E18, fn_80025EF4, fn_80025EE8, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_80025E48,
    fn_800D568C, fn_800699DC, fn_80025EA4, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};
__declspec(weak) MenuItemVt lbl_80379230 = { /* lbl_804CB148: units */
    0, 0,
    fn_80024E18, fn_80025F7C, fn_80025F70, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_80025EFC,
    fn_800D568C, fn_800699DC, fn_80025F34, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_80069984,
};

/* The list of the second menu */
MapMenuItem* lbl_804CA068[] = { &lbl_804CB168, 0 };
#endif

static inline void MenuBaseInit(MapMenu* m) { m->vt = lbl_80383F28; }
static inline void MapMenuInit(MapMenu* m, MapMenuItem** items) { MenuBaseInit(m); m->items = items; m->vt = lbl_80380360; }

void fn_80025A74(void) {
    lbl_804CB148.vt = &lbl_80379230;
    lbl_804CB14C.vt = &lbl_803791D8;
    lbl_804CB150.vt = &lbl_80379180;
    lbl_804CB154.vt = &lbl_80379128;
    lbl_804CB158.vt = &lbl_803790D0;
    MapMenuInit(&lbl_804CB160, lbl_80379060);
    lbl_804CB168.vt = &lbl_80379078;
    MapMenuInit(&lbl_804CB170, lbl_804CA068);
}
}
