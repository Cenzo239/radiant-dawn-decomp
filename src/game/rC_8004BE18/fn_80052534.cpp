/* fn_80052534: static initialiser (__sinit) of the menu that the commands MMM_ORDER and MMM_DEMAND open (fn_80051FF4).
 * Exact; the names are guesses. It is written as plain stores; the original is compiler-generated, from roughly
 *
 *     static EntryF f;  (five such entries)      static MenuItem* list[] = { &f, &e, &n, &m, &s, 0 };
 *     static OrderMenu menu(list);
 *
 * The menu is built by an inline constructor that calls the one of its base class first (a store of the base table that
 * is overwritten later), then sets the list and its own table.
 *
 * The original file goes from 0x80051FF4 to 0x800527F8: the functions behind this one are the virtual functions of the
 * entries. Its .data 0x8037D938-0x8037DB60 and .sbss 0x804CB3F8-0x804CB418 are defined here, at their original place. The
 * string pool is made of the literals of fn_80051FF4 and fn_80052264; the message ids of the entries are in
 * rC2_8005259C/fn_800526C8.cpp. */
#include "game/rC_8004BE18/types.h"
#include "game/rA_800068A0/menu_vt.h"

struct OrderEntry { MenuItemVt5C* vt; };              /* entry of the menu: no data besides its class pointer */
struct OrderMenu { OrderEntry** entries; void* vt; }; /* zero-terminated list of the entries, class pointer */

extern "C" {
extern u8 lbl_80383F28[]; /* class table of the base class of the menus */
extern u8 lbl_803802CC[]; /* class table of the menu */

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern OrderEntry lbl_804CB3FC, lbl_804CB400, lbl_804CB404, lbl_804CB408, lbl_804CB40C;
extern OrderMenu lbl_804CB410;
extern OrderEntry* lbl_8037D938[6];
extern MenuItemVt5C lbl_8037D990, lbl_8037D9EC, lbl_8037DA48, lbl_8037DAA4, lbl_8037DB00;
#else

u8 lbl_804CB3F8;         /* the command that opened the menu: 0x33 order, 0x34 demand */
OrderEntry lbl_804CB3FC; /* "F" */
OrderEntry lbl_804CB400; /* "E" */
OrderEntry lbl_804CB404; /* "N" */
OrderEntry lbl_804CB408; /* "M" */
OrderEntry lbl_804CB40C; /* "S" */
OrderMenu lbl_804CB410;  /* opened by fn_80051FF4 */

/* Entries of the menu, from top to bottom */
OrderEntry* lbl_8037D938[] = {
    &lbl_804CB3FC, &lbl_804CB400, &lbl_804CB404, &lbl_804CB408, &lbl_804CB40C, 0,
};

/* Process in which the player picks the tile of the order 3, started by fn_800524B4. Commands: low half of a word the
 * operation, high half its argument. */
void fn_8005211C(void);
void fn_80052264(void);
void fn_80052440(void);
void fn_800527F8(void);
void* lbl_8037D950[] = {
    (void*)0x100A,                     /* next frame */
    (void*)0x200F, (void*)fn_8005211C, /* shows the range of the unit, with the cursor on the last tile picked */
    (void*)0x1206,                     /* waits for the camera */
    (void*)0x1001,                     /* label 0 */
    (void*)0x100A,                     /* next frame */
    (void*)0x200F, (void*)fn_80052264, /* A or B button: goes to label 0x63 */
    (void*)0x200F, (void*)fn_800527F8, /* moves the cursor */
    (void*)0x100C,                     /* goto label 0 */
    (void*)0x631001,                   /* label 0x63 */
    (void*)0x200F, (void*)fn_80052440, /* the cursor goes back to the unit */
    (void*)0x1206,                     /* waits for the camera */
    0,
};

/* Functions of the class tables. Those of the entries are the ones from 0x8005259C on, the others belong to the base
 * classes. */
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
void fn_8005259C(void);
void fn_8005260C(void);
void fn_800526C8(void);
void fn_800526D0(void);
void fn_800526EC(void);
void fn_80052708(void);
void fn_80052710(void);
void fn_8005272C(void);
void fn_80052748(void);
void fn_80052750(void);
void fn_8005276C(void);
void fn_80052788(void);
void fn_800527A8(void);
void fn_800527B0(void);
void fn_800527B8(void);
void fn_800527C0(void);
void fn_800527E0(void);
void fn_800527E8(void);
void fn_800527F0(void);
void fn_800699DC(void);
void fn_80069B0C(void);
void fn_800D5684(void);
void fn_800D568C(void);

/* Classes of the entries, last one first. They add one virtual function, the number of the order (v58); the message ids
 * of text and help depend on the command (MM_O*, MH_O* order, MM_D*, MH_D* demand). The tables are weak (the virtual
 * functions were inline): the code reaches each one by name. */
__declspec(weak) MenuItemVt5C lbl_8037D990 = { /* lbl_804CB40C: MM_OS or MM_DS, order 4 */
    {
        0, 0,
        fn_80024E18, fn_800526EC, fn_800526D0, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_800D5684,
        fn_800D568C, fn_800699DC, fn_8005259C, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
        fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_8005260C,
    },
    fn_800526C8,
};
__declspec(weak) MenuItemVt5C lbl_8037D9EC = { /* lbl_804CB408: MM_OM or MM_DM, order 3: a tile */
    {
        0, 0,
        fn_80024E18, fn_8005272C, fn_80052710, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_800D5684,
        fn_800D568C, fn_800699DC, fn_8005259C, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
        fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_8005260C,
    },
    fn_80052708,
};
__declspec(weak) MenuItemVt5C lbl_8037DA48 = { /* lbl_804CB404: MM_ON or MM_DN, order 0 */
    {
        0, 0,
        fn_80024E18, fn_8005276C, fn_80052750, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_800D5684,
        fn_800D568C, fn_800699DC, fn_8005259C, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
        fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_8005260C,
    },
    fn_80052748,
};
__declspec(weak) MenuItemVt5C lbl_8037DAA4 = { /* lbl_804CB400: MM_DE, order 1; only for the command demand */
    {
        0, 0,
        fn_80024E18, fn_800527B8, fn_800527B0, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_80052788,
        fn_800D568C, fn_800699DC, fn_8005259C, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
        fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_8005260C,
    },
    fn_800527A8,
};
__declspec(weak) MenuItemVt5C lbl_8037DB00 = { /* lbl_804CB3FC: MM_OF, order 2; only for the command order */
    {
        0, 0,
        fn_80024E18, fn_800527F0, fn_800527E8, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_800527C0,
        fn_800D568C, fn_800699DC, fn_8005259C, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
        fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_8005260C,
    },
    fn_800527E0,
};
#endif

static inline void MenuBaseInit(OrderMenu* m) { m->vt = lbl_80383F28; }
static inline void OrderMenuInit(OrderMenu* m, OrderEntry** entries)
{
    MenuBaseInit(m);
    m->entries = entries;
    m->vt = lbl_803802CC;
}

void fn_80052534(void)
{
    lbl_804CB3FC.vt = &lbl_8037DB00;
    lbl_804CB400.vt = &lbl_8037DAA4;
    lbl_804CB404.vt = &lbl_8037DA48;
    lbl_804CB408.vt = &lbl_8037D9EC;
    lbl_804CB40C.vt = &lbl_8037D990;
    OrderMenuInit(&lbl_804CB410, lbl_8037D938);
}
}
