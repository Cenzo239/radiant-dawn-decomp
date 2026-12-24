/* The menu of the base (the camp between two chapters): its commands, the menus they open, the script of the base
 * process and the rest of the data of the original source file (801D23AC-801D5914).
 *
 * A command is a class without data, only a class table with the functions for its text, help text, usability, colour
 * and effect (fn_801D40AC to fn_801D5448). The inline functions that make the menus hold the commands. */
#include "game/rR_80175E5C/menu.h"

#define F(p, t, o) (*(t*)((u8*)(p) + (o)))

typedef void (*VFn)(void); /* function of a class table */

struct Cmd {
    void* vt;
    Cmd(void* t) { vt = t; }
};

/* The talk command remembers whether there is anything to listen to (fn_801D4DA8), for its colour. */
struct TalkCmd : public Cmd {
    u8 any;
    TalkCmd(void* t) : Cmd(t) {}
};

/* What fn_800D5448 makes a menu from: the data of the class MenuDef (menu.h). */
struct MenuData {
    Cmd** cmds;     /* 0x00: its commands, the last one is 0 */
    void* vt;       /* 0x04 */
    s16 x, y, w, h; /* 0x08 */
    s16 cmdX, cmdY; /* 0x10: place of the first command */
    s16 x14, x16;
    f32 z;          /* 0x18 */
    s16 cmdH;       /* 0x1C: height of a command */
    s16 frames;     /* 0x1E: frames it takes to open or to close */
};

extern "C" {
extern volatile u32 lbl_804CB700;
extern Pad* lbl_804CB5B8;
extern u8 lbl_8041EB20[];
extern u8 lbl_8038C8A8[]; /* class table of the base class of the menus */
/* the class tables of the commands and of the two menus, the script and the strings: defined below */
extern VFn lbl_8038B668[22], lbl_8038B6C0[22], lbl_8038B718[22], lbl_8038B770[22], lbl_8038B7C8[22], lbl_8038B820[22],
    lbl_8038B878[22], lbl_8038B8D0[22], lbl_8038B928[22], lbl_8038B980[22], lbl_8038B9D8[22], lbl_8038BA30[22],
    lbl_8038BA88[22], lbl_8038BAE0[22], lbl_8038BB38[22], lbl_8038BB90[22], lbl_8038BBE8[22];
extern VFn lbl_8038BC40[42], lbl_8038BCE8[42];
extern void* lbl_8038B160[0x142];
extern char lbl_8038BE1C[], lbl_8038BE28[], lbl_8038BE38[], lbl_8038BE44[], lbl_8038BE54[], lbl_8038BE60[], lbl_8038BE70[],
    lbl_8038BE7C[], lbl_8038BE88[], lbl_8038BEC0[], lbl_8038BEF0[], lbl_8038BF2C[], lbl_8038BF64[], lbl_8038BF90[],
    lbl_8038BFBC[], lbl_8038BFE8[], lbl_8038C028[];
void fn_801E6B64(void*, void*, f32, f32);
void* fn_80083B84(void*);
void fn_80083DC4(void*, int);
void* fn_800CD204(int);
void fn_80080508(Color);
void fn_80080ABC(int, f32);
ItemProc* fn_80085EF8(u8);
int fn_801A2224(void*);
int fn_802450BC(void*);
void* fn_8024BC94();
void* fn_80079150(int);
void* fn_800D5448(void*, void*, int);
void fn_8008319C(void*);
void fn_800E24F8(const char*);
void fn_800C7B18(const char*, int);
u8 fn_801E7024();
u8 fn_801E7114();
u8 fn_801E70C4();

/* functions of this file */
void fn_801D2458(u8* p);
void fn_801D39C0(u8* p);
int fn_801D41FC(void*, MenuProc* m, ItemProc* it);
int fn_801D43A8(void*, MenuProc* m, ItemProc* it);
int fn_801D44F8(void*, MenuProc* m, ItemProc* it);
int fn_801D4648(void*, MenuProc* m, ItemProc* it);
int fn_801D474C();
int fn_801D4798(void*, MenuProc* m, ItemProc* it);
int fn_801D489C();
int fn_801D4940(void*, MenuProc* m, ItemProc* it);
int fn_801D4A44();
int fn_801D4A90(void*, MenuProc* m, ItemProc* it);
int fn_801D4C18(void*, MenuProc* m, ItemProc* it);
void fn_801D4CC4(u8* obj, void*, ItemProc* it);
int fn_801D4E1C(void*, MenuProc* m, ItemProc* it);
void fn_801D4EC8(void*, void*, ItemProc* it);
int fn_801D4F74(void*, MenuProc* m, ItemProc* it);
int fn_801D50DC(void*, MenuProc* m, ItemProc* it);
void fn_801D550C(void* a, MenuProc* m);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* Commands of the process scripts (interpreter: fn_80085F0C). A command word holds its argument in the upper half and its
 * length in words in bits 12-15. The names are guesses from what the function of each command does. */
#define PS_CMD(op, arg) ((void*)(((arg) << 16) | (op)))
#define PS_END 0
#define PS_LABEL(n) PS_CMD(0x1001, n)
#define PS_NAME(s) PS_CMD(0x2003, 0), (void*)(s)
#define PS_ON_END(f) PS_CMD(0x2004, 0), (void*)(f)
#define PS_ON_IDLE(f) PS_CMD(0x2005, 0), (void*)(f)       /* called every frame, after the script */
#define PS_ONLY_ONE PS_CMD(0x1007, 0)                     /* ends the process if its script already runs */
#define PS_YIELD PS_CMD(0x100A, 0)
#define PS_STOP PS_CMD(0x100B, 0)                         /* stays here until something ends the process */
#define PS_GOTO(n) PS_CMD(0x100C, n)
#define PS_CALL(f) PS_CMD(0x200F, 0), (void*)(f)
#define PS_GOTO_IFNOT(n, f) PS_CMD(0x2011, n), (void*)(f) /* goto n if f returns 0 */
#define PS_LOOP(f) PS_CMD(0x201A, 0), (void*)(f)          /* calls f every frame until it breaks the loop (fn_80083B78) */
#define PS_FADE(mode, ms) PS_CMD(0x2102, mode), (void*)(ms) /* starts a screen fade (fn_800C835C) */
#define PS_FADE2(mode, ms) PS_CMD(0x2103, mode), (void*)(ms) /* the same; they differ only in mode 7 */
#define PS_WAIT_FADE PS_CMD(0x1104, 0)
/* modes of a fade */
#define FADE_BLACK 1 /* at once */
#define FADE_FROM_BLACK 2
#define FADE_TO_BLACK 3
#define FADE_FROM_WHITE 5

/* E_BaseToken: a mark that the base is starting. fn_801D3D78 creates it with BaseProc, fn_801D2744 ends it by name. */
#pragma push
#pragma readonly_strings on /* its name is in .rodata, and so is the one of BaseProc */
void* lbl_8038B0F0[6] = {
    PS_NAME("E_BaseToken"),
    PS_ONLY_ONE,
    PS_STOP,
    PS_END,
};
#pragma pop
#endif

/* ---- the menus and their commands ---- */

/* What the menus that the base menu opens have in common. */
static inline MenuData* NewSubMenu(Cmd** cmds) {
    MenuData* d = (MenuData*)fn_80079150(sizeof(MenuData));
    if (d != NULL) {
        d->cmds = cmds;
        d->vt = lbl_8038C8A8;
        d->x = 0;
        d->y = 0;
        d->w = 0x80;
        d->h = 0;
        d->cmdX = 2;
        d->cmdY = 0xC;
        d->x14 = 0x10;
        d->x16 = 0;
        d->z = 0.0f;
        d->cmdH = 0x20;
        d->frames = 4;
        d->vt = lbl_8038BC40;
    }
    return d;
}

static inline MenuData* NewLibraryMenu() {
    static Cmd results(lbl_8038B718);
    static Cmd dictionary(lbl_8038B6C0);
    static Cmd relations(lbl_8038B668);
    static Cmd* cmds[] = { &results, &dictionary, &relations, 0 }; /* lbl_8038B108 */
    return NewSubMenu(cmds);
}

static inline MenuData* NewGrowMenu() {
    static Cmd exp(lbl_8038B7C8);
    static Cmd skills(lbl_8038B770);
    static Cmd* cmds[] = { &exp, &skills, 0 }; /* lbl_8038B118 */
    return NewSubMenu(cmds);
}

static inline MenuData* NewShopMenu() {
    static Cmd weapons(lbl_8038B928);
    static Cmd items(lbl_8038B8D0);
    static Cmd bargains(lbl_8038B878);
    static Cmd forge(lbl_8038B820);
    static Cmd* cmds[] = { &weapons, &items, &bargains, &forge, 0 }; /* lbl_8038B124 */
    return NewSubMenu(cmds);
}

static inline MenuData* NewBaseMenu() {
    static Cmd items(lbl_8038BBE8);
    static Cmd shop(lbl_8038BB90);
    static Cmd grow(lbl_8038BB38);
    static Cmd support(lbl_8038BAE0);
    static TalkCmd talk(lbl_8038BA88);
    static Cmd library(lbl_8038BA30);
    static Cmd save(lbl_8038B9D8);
    static Cmd ready(lbl_8038B980);
    static Cmd* cmds[] = { &items, &shop, &grow, &support, &talk, &library, &save, &ready, 0 }; /* lbl_8038B138 */
    MenuData* d = (MenuData*)fn_80079150(sizeof(MenuData));
    if (d != NULL) {
        d->cmds = cmds;
        d->vt = lbl_8038C8A8;
        d->x = 0;
        d->y = 0;
        d->w = 0xC0;
        d->h = 0x1C0;
        d->cmdX = -0x20;
        d->cmdY = 0x59;
        d->x14 = 0;
        d->x16 = 0;
        d->z = 10.0f;
        d->cmdH = 0x22;
        d->vt = lbl_8038BCE8;
        d->frames = 0;
    }
    d->z = 890.0f;
    d->frames = 0;
    return d;
}

/* Opens a menu to the right of the base menu. */
static inline void* OpenSubMenu(MenuData* d, void* parent, int y) {
    d->x = 0xDA;
    d->y = y;
    d->w = 0x8A;
    d->x14 = 0;
    d->z = 880.0f;
    d->frames = 4;
    return fn_800D5448(d, parent, 0);
}

/* ---- the functions ---- */

/* Effect of a command: a greyed one shows its help text, any other one jumps to its label of BaseProc. */
#define HELPITEM(name, tbl, sc) \
int name(void*, MenuProc* m, ItemProc* it) { \
    if (it->state == 2) { \
        s16 ix = it->x; \
        int a = (s16)m->def->v60(); \
        f32 fx = a + ix; \
        s16 iy = it->y; \
        int b = (s16)m->def->v64(); \
        fn_801E6B64(tbl, m, fx, b + iy); \
        return 0; \
    } \
    void* p = fn_80083B84(lbl_8038B160); \
    F(p, MenuProc*, 0x50) = m; \
    fn_80083DC4(p, sc); \
    return 4; \
}

HELPITEM(fn_801D41FC, lbl_8038C028, 0x10)
HELPITEM(fn_801D43A8, lbl_8038BFE8, 0xB)
HELPITEM(fn_801D44F8, lbl_8038BFBC, 0xA)
HELPITEM(fn_801D4648, lbl_8038BF90, 9)
HELPITEM(fn_801D4798, lbl_8038BF64, 8)
HELPITEM(fn_801D4940, lbl_8038BF2C, 0x17)

int fn_801D4C18(void*, MenuProc* m, ItemProc* it) {
    if (it->state == 2) {
        fn_801E6B64(lbl_8038BEF0, m, m->x + it->x, m->y + it->y);
        return 0;
    }
    void* p = fn_80083B84(lbl_8038B160);
    F(p, MenuProc*, 0x50) = m;
    fn_80083DC4(p, 0x12);
    return 4;
}

int fn_801D4E1C(void*, MenuProc* m, ItemProc* it) {
    if (it->state == 2) {
        fn_801E6B64(lbl_8038BEC0, m, m->x + it->x, m->y + it->y);
        return 0;
    }
    void* p = fn_80083B84(lbl_8038B160);
    F(p, MenuProc*, 0x50) = m;
    fn_80083DC4(p, 0x11);
    return 4;
}

void fn_801D4CC4(u8* obj, void*, ItemProc* it) {
    if (it->state == 2) {
        fn_80080508(*(Color*)fn_800CD204(0));
    } else if ((int)obj[4] != 0) {
        fn_80080508(*(Color*)fn_800CD204(0x13));
        fn_80080ABC(1, 2.0f);
    } else {
        fn_80080508(*(Color*)fn_800CD204(0x1D));
        fn_80080ABC(1, 2.0f);
    }
}

void fn_801D4EC8(void*, void*, ItemProc* it) {
    if (it->state == 2) {
        fn_80080508(*(Color*)fn_800CD204(0));
    } else {
        fn_80080508(*(Color*)fn_800CD204(0x1D));
        fn_80080ABC(1, 2.0f);
    }
}

int fn_801D4A44() {
    int v = fn_802450BC(fn_8024BC94());
    int r = 2;
    if (v != 0) r = 0;
    return r;
}

int fn_801D474C() { return (fn_801E7114() == 0) ? 2 : 0; }
int fn_801D489C() { return (fn_801E70C4() == 0) ? 2 : 0; }

/* Opens the base menu. */
void fn_801D39C0(u8* p) {
    void* m = fn_800D5448(NewBaseMenu(), p, 0);
    fn_8008319C(m);
    F(p, void*, 0x4C) = m;
}

/* Opens the base menu with the menu of MMM_EDUCATE already open in it. */
void fn_801D2458(u8* p) {
    u8* m = (u8*)fn_800D5448(NewBaseMenu(), p, 0);
    fn_8008319C(m);
    m[0xA6] = 2;
    m[0xA5] = 0;
    F(p, void*, 0x4C) = m;
    u8* n = (u8*)OpenSubMenu(NewGrowMenu(), m, 0xBF);
    n[0xA5] = 0;
    F(p, void*, 0x50) = n;
}

int fn_801D4A90(void*, MenuProc* m, ItemProc* it) {
    if (it->state == 2) return 0;
    MenuData* d = NewLibraryMenu();
    OpenSubMenu(d, m, it->vis * 0x22 + 0x59);
    return 4;
}

int fn_801D4F74(void*, MenuProc* m, ItemProc* it) {
    if (it->state == 2) return 0;
    MenuData* d = NewGrowMenu();
    OpenSubMenu(d, m, it->vis * 0x22 + 0x59);
    return 4;
}

int fn_801D50DC(void*, MenuProc* m, ItemProc* it) {
    if (it->state == 2) {
        if (fn_801E7024() == 0) {
            s16 ix = it->x;
            int a = (s16)m->def->v60();
            f32 fx = a + ix;
            s16 iy = it->y;
            int b = (s16)m->def->v64();
            fn_801E6B64(lbl_8038BE88, m, fx, b + iy);
            return 0;
        }
        return 0;
    }
    fn_800E24F8(lbl_8038BE7C);
    fn_800E24F8(lbl_8038BE70);
    fn_800C7B18(lbl_8038BE60, 0);
    fn_800C7B18(lbl_8038BE54, 0);
    fn_800C7B18(lbl_8038BE44, 0);
    fn_800C7B18(lbl_8038BE38, 0);
    fn_800C7B18(lbl_8038BE28, 0);
    fn_800C7B18(lbl_8038BE1C, 0);
    MenuData* d = NewShopMenu();
    OpenSubMenu(d, m, it->vis * 0x22 + 0x59);
    return 4;
}

#if !TARGET_PC
/* ---- the rest of the data, in the order of the original ----
 *
 * It comes after the functions that use it: the compiler reaches data it has already seen through the start of the
 * section, and the original reaches each of these objects by its own address, because they belonged to inline functions
 * and classes. fn_801D550C, which uses none of it, stays last: what follows the last function of a file does not get into
 * the source of the link unit. */

/* functions of other files (only their addresses matter here) */
void fn_80024DA0(void); void fn_80024DA8(void); void fn_80024DB0(void); void fn_80024DB8(void); void fn_80024DC0(void);
void fn_80024DC8(void); void fn_80024DD0(void); void fn_80024DD8(void); void fn_80024DE0(void); void fn_80024DFC(void);
void fn_80024E18(void); void fn_80024E20(void); void fn_80024E4C(void); void fn_80024E58(void); void fn_80024E80(void);
void fn_80024E90(void); void fn_80024E98(void); void fn_80024EA0(void); void fn_80024EA8(void); void fn_80051E84(void);
void fn_80051E8C(void); void fn_80068C08(void); void fn_80068C58(void); void fn_800C7FA0(void); void fn_800C7FC4(void);
void fn_800D4538(void); void fn_800D4570(void); void fn_800D45A8(void); void fn_800D4A10(void); void fn_800D4CF0(void);
void fn_800D4D68(void); void fn_800D4DFC(void); void fn_800D5684(void); void fn_800D568C(void); void fn_80175154(void);
void fn_8017515C(void); void fn_80175164(void); void fn_8017516C(void); void fn_80175174(void); void fn_8017517C(void);
void fn_80175188(void); void fn_80175190(void); void fn_80175198(void); void fn_801751A0(void); void fn_801751A8(void);
void fn_801751B0(void); void fn_801751B8(void); void fn_801DDDE8(void); void fn_801DDDF8(void); void fn_801DDE18(void);
void fn_801DDEC8(void); void fn_801DE060(void); void fn_801DE160(void); void fn_801DE348(void); void fn_801DE3B8(void);
void fn_801DE450(void); void fn_801DEC74(void); void fn_801DEDCC(void); void fn_801DEE18(void); void fn_801DEE1C(void);
void fn_801DEE70(void); void fn_801E2424(void); void fn_801E2924(void); void fn_801E2DF4(void); void fn_801E2DF8(void);
void fn_801E2DFC(void); void fn_801E58A0(void);
void fn_801D2744(void); void fn_801D2AC0(void); void fn_801D2BB0(void); void fn_801D2C54(void); void fn_801D2C5C(void);
void fn_801D2D1C(void); void fn_801D2D80(void); void fn_801D2D88(void); void fn_801D2E60(void); void fn_801D2EB4(void);
void fn_801D2F8C(void); void fn_801D2FE0(void); void fn_801D30B8(void); void fn_801D3104(void); void fn_801D31DC(void);
void fn_801D3230(void); void fn_801D3290(void); void fn_801D32D0(void); void fn_801D3330(void); void fn_801D3370(void);
void fn_801D33B0(void); void fn_801D33B4(void); void fn_801D33EC(void); void fn_801D342C(void); void fn_801D346C(void);
void fn_801D3470(void); void fn_801D34A8(void); void fn_801D34E8(void); void fn_801D34EC(void); void fn_801D3524(void);
void fn_801D3564(void); void fn_801D3568(void); void fn_801D35A0(void); void fn_801D35E0(void); void fn_801D363C(void);
void fn_801D3674(void); void fn_801D36B4(void); void fn_801D3710(void); void fn_801D3748(void); void fn_801D37D4(void);
void fn_801D3848(void); void fn_801D3888(void); void fn_801D38C8(void); void fn_801D3908(void); void fn_801D390C(void);
void fn_801D3B94(void); void fn_801D3C64(void); void fn_801D40AC(void); void fn_801D4104(void); void fn_801D4110(void);
void fn_801D411C(void); void fn_801D4174(void); void fn_801D4180(void); void fn_801D418C(void); void fn_801D41E4(void);
void fn_801D41F0(void); void fn_801D4300(void); void fn_801D4338(void); void fn_801D4344(void); void fn_801D4350(void);
void fn_801D4394(void); void fn_801D439C(void); void fn_801D44AC(void); void fn_801D44E0(void); void fn_801D44EC(void);
void fn_801D45FC(void); void fn_801D4630(void); void fn_801D463C(void); void fn_801D4780(void); void fn_801D478C(void);
void fn_801D48D0(void); void fn_801D48DC(void); void fn_801D48E8(void); void fn_801D492C(void); void fn_801D4934(void);
void fn_801D4A78(void); void fn_801D4A84(void); void fn_801D4C00(void); void fn_801D4C0C(void); void fn_801D4DA8(void);
void fn_801D4E04(void); void fn_801D4E10(void); void fn_801D4F60(void); void fn_801D4F68(void); void fn_801D50C4(void);
void fn_801D50D0(void); void fn_801D5398(void); void fn_801D53CC(void); void fn_801D53D8(void); void fn_801D53E4(void);
void fn_801D543C(void); void fn_801D5448(void); void fn_801D5454(void); void fn_801D54C0(void); void fn_801D56F0(void);
void fn_801D5740(void); void fn_801D577C(void); void fn_801D57FC(void); void fn_801D5804(void); void fn_801D586C(void);
void fn_801D5878(void); void fn_801D5884(void); void fn_801D588C(void); void fn_801D5894(void); void fn_801D58D4(void);

/* BaseProc: the base screen. A command of the menu jumps to its label (fn_80083DC4), which locks the menu, opens a screen
 * over the base and goes back to label 3 when the screen has closed. */
#pragma push
#pragma readonly_strings on
void* lbl_8038B160[0x142] = {
    PS_NAME("BaseProc"),
    PS_ON_END(fn_801D3C64),
    PS_YIELD,
    PS_CALL(fn_801D2BB0), /* starts to load the files */
    PS_LOOP(fn_801D2AC0), /* waits for them */
    PS_LABEL(0),
    PS_CALL(fn_801D2744), /* background, help window, music */
    PS_CALL(fn_801D3B94),
    PS_ON_IDLE(fn_801E58A0),
    PS_GOTO_IFNOT(1, fn_800C7FA0), /* is the screen black? */
    PS_FADE2(FADE_FROM_BLACK, 500),
    PS_GOTO(1),
    PS_GOTO_IFNOT(1, fn_800C7FC4), /* is the screen white? */
    PS_FADE2(FADE_FROM_WHITE, 500),
    PS_GOTO(1),
    PS_LABEL(1),
    PS_CALL(fn_80068C58),
    PS_LABEL(2),
    PS_CALL(fn_801D39C0), /* opens the menu */
    PS_LOOP(fn_801D390C), /* the first time, the event MID_FIRST_BASE */
    PS_LABEL(3),
    PS_LOOP(fn_801D3908), /* the menu */

    PS_LABEL(4), /* MMM_ITEM_DISPOS */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D38C8),
    PS_LABEL(5),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D3888),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(6),
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_BLACK, 0),
    PS_WAIT_FADE,
    PS_CALL(fn_801D3848),
    PS_GOTO(5),

    PS_LABEL(0x18), /* MMM_READY: asks whether to leave the base */
    PS_CALL(fn_801D37D4),
    PS_LOOP(fn_801D3748),
    PS_GOTO(3),

    PS_LABEL(8), /* MMM_WSHOP */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D3710),
    PS_CALL(fn_801D36B4),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D3674),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(9), /* MMM_ISHOP */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D363C),
    PS_CALL(fn_801D35E0),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D35A0),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(0xA), /* MMM_SSHOP */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D3568),
    PS_CALL(fn_801D3564),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D3524),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(0xB), /* MMM_FSHOP */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D34EC),
    PS_CALL(fn_801D34E8),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D34A8),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(0xC), /* MMM_ASSIGN_EXP */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D3470),
    PS_CALL(fn_801D346C),
    PS_LABEL(0xD),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D342C),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(0xE),
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_BLACK, 0),
    PS_WAIT_FADE,
    PS_CALL(fn_801D33EC),
    PS_GOTO(0xD),

    PS_LABEL(0x10), /* MMM_EDIT_SKL */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D33B4),
    PS_CALL(fn_801D33B0),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D3370),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(0x11), /* MMM_BSUPPORT */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D3330),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D32D0),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(0x12), /* MMM_CONVERSATION */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D3290),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D3230),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(0x13), /* MMM_BRESULT */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D31DC),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D3104),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(0x14), /* no command of the menu uses it */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D30B8),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D2FE0),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(0x15), /* MMM_DICT */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D2F8C),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D2EB4),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(0x16), /* MMM_PCHART */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D2E60),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D2D88),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(0x17), /* MMM_SAVE */
    PS_CALL(fn_801D2D80),
    PS_FADE(FADE_TO_BLACK, 300),
    PS_WAIT_FADE,
    PS_CALL(fn_801D2D1C),
    PS_FADE2(FADE_FROM_BLACK, 300),
    PS_LOOP(fn_801D2C5C),
    PS_CALL(fn_801D2C54),
    PS_GOTO(3),

    PS_LABEL(7), /* sets everything up again, then label 6 */
    PS_FADE(FADE_BLACK, 0),
    PS_CALL(fn_801D2BB0),
    PS_LOOP(fn_801D2AC0),
    PS_CALL(fn_801D2744),
    PS_ON_IDLE(fn_801E58A0),
    PS_CALL(fn_80068C58),
    PS_GOTO(6),

    PS_LABEL(0xF), /* the same with the menu open at MMM_EDUCATE, then label 0xE */
    PS_FADE(FADE_BLACK, 0),
    PS_CALL(fn_801D2BB0),
    PS_LOOP(fn_801D2AC0),
    PS_CALL(fn_801D2744),
    PS_ON_IDLE(fn_801E58A0),
    PS_CALL(fn_80068C58),
    PS_CALL(fn_801D2458),
    PS_GOTO(0xE),

    PS_LABEL(0x19), /* leaves the base (fn_801D3748) */
    PS_FADE(FADE_TO_BLACK, 500),
    PS_WAIT_FADE,
    PS_CALL(fn_80068C08),
    PS_END,
};
#pragma pop

/* the mask over the background */
extern const char lbl_8036EA88[];
const char lbl_8036EA88[] = "RID_BASE_BGMASK";

/* Class tables of the commands (class MenuItem of menu.h). What is not an argument here is the same in all of them. */
#define CMD_TABLE(text, help, usable, draw, action, state, colour) { \
    0, 0, \
    fn_80024E18, \
    (VFn)text,   /* 0x0C: MMM_ message */ \
    (VFn)help,   /* 0x10: MH_ message */ \
    fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, \
    (VFn)usable, /* 0x24: 0 usable, 2 greyed, 3 hidden */ \
    fn_800D568C, \
    (VFn)draw,   /* 0x2C */ \
    (VFn)action, /* 0x30: effect when it is chosen */ \
    fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0, fn_80024DA8, fn_80024DA0, \
    (VFn)state,  /* 0x50: brightness, half for a command that is not active */ \
    (VFn)colour, /* 0x54: colour of the text */ \
}
#define SUB_CMD(text, help, usable, action) CMD_TABLE(text, help, usable, fn_801DE450, action, fn_801DE348, fn_801DE3B8)
#define BASE_CMD(text, help, usable, action, colour) CMD_TABLE(text, help, usable, fn_801DEE70, action, fn_801DEE1C, colour)

/* of the menu of MMM_LIBRARY */
VFn lbl_8038B668[22] = SUB_CMD(fn_801D4110, fn_801D4104, fn_800D5684, fn_801D40AC); /* MMM_PCHART */
VFn lbl_8038B6C0[22] = SUB_CMD(fn_801D4180, fn_801D4174, fn_800D5684, fn_801D411C); /* MMM_DICT */
VFn lbl_8038B718[22] = SUB_CMD(fn_801D41F0, fn_801D41E4, fn_800D5684, fn_801D418C); /* MMM_BRESULT */
/* of the menu of MMM_EDUCATE */
VFn lbl_8038B770[22] = SUB_CMD(fn_801D4344, fn_801D4338, fn_801D4300, fn_801D41FC); /* MMM_EDIT_SKL */
VFn lbl_8038B7C8[22] = SUB_CMD(fn_801D439C, fn_801D4394, fn_800D5684, fn_801D4350); /* MMM_ASSIGN_EXP */
/* of the menu of MMM_SHOP */
VFn lbl_8038B820[22] = SUB_CMD(fn_801D44EC, fn_801D44E0, fn_801D44AC, fn_801D43A8); /* MMM_FSHOP */
VFn lbl_8038B878[22] = SUB_CMD(fn_801D463C, fn_801D4630, fn_801D45FC, fn_801D44F8); /* MMM_SSHOP */
VFn lbl_8038B8D0[22] = SUB_CMD(fn_801D478C, fn_801D4780, fn_801D474C, fn_801D4648); /* MMM_ISHOP */
VFn lbl_8038B928[22] = SUB_CMD(fn_801D48DC, fn_801D48D0, fn_801D489C, fn_801D4798); /* MMM_WSHOP */
/* of the base menu */
VFn lbl_8038B980[22] = BASE_CMD(fn_801D4934, fn_801D492C, fn_800D5684, fn_801D48E8, fn_801DE3B8); /* MMM_READY */
VFn lbl_8038B9D8[22] = BASE_CMD(fn_801D4A84, fn_801D4A78, fn_801D4A44, fn_801D4940, fn_801DE3B8); /* MMM_SAVE */
VFn lbl_8038BA30[22] = BASE_CMD(fn_801D4C0C, fn_801D4C00, fn_800D5684, fn_801D4A90, fn_801DE3B8); /* MMM_LIBRARY */
VFn lbl_8038BA88[22] = BASE_CMD(fn_801D4E10, fn_801D4E04, fn_801D4DA8, fn_801D4C18, fn_801D4CC4); /* MMM_CONVERSATION */
VFn lbl_8038BAE0[22] = BASE_CMD(fn_801D4F68, fn_801D4F60, fn_800D5684, fn_801D4E1C, fn_801D4EC8); /* MMM_BSUPPORT */
VFn lbl_8038BB38[22] = BASE_CMD(fn_801D50D0, fn_801D50C4, fn_800D5684, fn_801D4F74, fn_801DE3B8); /* MMM_EDUCATE */
VFn lbl_8038BB90[22] = BASE_CMD(fn_801D53D8, fn_801D53CC, fn_801D5398, fn_801D50DC, fn_801DE3B8); /* MMM_SHOP */
VFn lbl_8038BBE8[22] = BASE_CMD(fn_801D5448, fn_801D543C, fn_800D5684, fn_801D53E4, fn_801DE3B8); /* MMM_ITEM_DISPOS */

/* Class tables of the menus (class MenuDef of menu.h): the ones that the base menu opens, and the base menu. */
VFn lbl_8038BC40[42] = {
    0, 0,
    fn_80024EA8, fn_80024EA0, fn_801DE060,
    fn_801D54C0,                /* 0x14: opens */
    fn_801D5454,                /* 0x18: closes */
    fn_801DDE18, fn_800D4538, fn_800D4570, fn_80024E98, fn_80024E90, fn_801DE160, fn_800D4A10,
    fn_800D4CF0, fn_800D4D68,
    fn_800D4DFC,                /* 0x40: buttons */
    fn_80024E80,
    fn_801751A8, fn_801751A0,   /* 0x48: place of the first command */
    fn_80175154, fn_8017515C,   /* 0x50: width and height */
    fn_801D5804, fn_801D57FC,   /* 0x58: width and height of a command */
    fn_801751B8, fn_801751B0,   /* 0x60: x and y */
    fn_8017516C, fn_80175164,   /* 0x68: frames to open and to close */
    fn_80175188,                /* 0x70: z */
    fn_80051E8C, fn_80051E84, fn_801D5878, fn_80024E58, fn_80024E4C, fn_801D586C, /* 0x74: sounds */
    fn_800D45A8,
    fn_801D58D4,                /* 0x90: destructor */
    fn_801DDEC8, fn_80175198, fn_80175190, fn_8017517C, fn_80175174,
};
VFn lbl_8038BCE8[42] = {
    0, 0,
    fn_80024EA8, fn_80024EA0, fn_801DEDCC,
    fn_801DDDE8,
    fn_801DDDF8,
    fn_801DDE18,
    fn_801D56F0,                /* 0x20: cancel, asks whether to leave the base */
    fn_800D4570, fn_80024E98, fn_80024E90, fn_801DEE18, fn_800D4A10,
    fn_800D4CF0, fn_800D4D68,
    (VFn)fn_801D550C,           /* 0x40: buttons */
    fn_80024E80,
    fn_801751A8, fn_801751A0,
    fn_80175154, fn_8017515C,
    fn_801D5804, fn_801D57FC,
    fn_801751B8, fn_801751B0,
    fn_8017516C, fn_80175164,
    fn_80175188,
    fn_80051E8C, fn_80051E84, fn_801D5878, fn_80024E58, fn_80024E4C, fn_801D586C,
    fn_800D45A8,
    fn_801D5894,
    fn_801DEC74, fn_80175198, fn_80175190, fn_8017517C, fn_80175174,
};

/* Class table of the heading of the screen (HbPanel in rF_8017F400/hb_panel.h): destructor, two getters that return 0, the
 * views of the outer and the inner rectangle, the drawing and three empty methods of the widget base. */
VFn lbl_8038BD90[11] = {
    0, 0, fn_801D577C, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_801D5740, fn_801E2DF4, fn_801E2DF8, fn_801E2DFC,
};

/* Strings of the functions: message ids (MESS_, MMM_, MH_), face ids (FID_), effect ids (EID_), files and sounds. */
char lbl_8038BDBC[] = "MESS_COMMON_HELP02"; /* fn_801D54C0 */
char lbl_8038BDD0[] = "MESS_COMMON_HELP01"; /* fn_801D5454 */
char lbl_8038BDE8[] = "MMM_ITEM_DISPOS";    /* fn_801D5448 */
char lbl_8038BDF8[] = "MH_BOUTFIT";         /* fn_801D543C */
char lbl_8038BE04[] = "MMM_SHOP";           /* fn_801D53D8 */
char lbl_8038BE10[] = "MH_BSHOP";           /* fn_801D53CC */
char lbl_8038BE1C[] = "FID_DAYNE_S";        /* fn_801D50DC, down to lbl_8038BE88 */
char lbl_8038BE28[] = "FID_CRIMEA_S";
char lbl_8038BE38[] = "FID_S_TRAIN";
char lbl_8038BE44[] = "FID_S_ANTIQUE";
char lbl_8038BE54[] = "FID_S_TOOL";
char lbl_8038BE60[] = "FID_S_WEAPON";
char lbl_8038BE70[] = "EID_ARROW3";
char lbl_8038BE7C[] = "EID_ARROW1";
char lbl_8038BE88[] = "MH_BSHOP_CLOSED";
char lbl_8038BE98[] = "MMM_EDUCATE";        /* fn_801D50D0 */
char lbl_8038BEA4[] = "MH_BGROW";           /* fn_801D50C4 */
char lbl_8038BEB0[] = "MMM_BSUPPORT";       /* fn_801D4F68 */
char lbl_8038BEC0[] = "MH_SUPPORT_NG";      /* fn_801D4E1C */
char lbl_8038BED0[] = "MMM_CONVERSATION";   /* fn_801D4E10 */
char lbl_8038BEE4[] = "MH_BCONV";           /* fn_801D4E04 */
char lbl_8038BEF0[] = "MH_INFO_NG";         /* fn_801D4C18 */
char lbl_8038BEFC[] = "MMM_LIBRARY";        /* fn_801D4C0C */
char lbl_8038BF08[] = "MH_BLIBRARY";        /* fn_801D4C00 */
char lbl_8038BF14[] = "MMM_SAVE";           /* fn_801D4A84 */
char lbl_8038BF20[] = "MH_BSAVE";           /* fn_801D4A78 */
char lbl_8038BF2C[] = "MH_MC_CERTITY_NG";   /* fn_801D4940 */
char lbl_8038BF40[] = "MMM_READY";          /* fn_801D4934 */
char lbl_8038BF4C[] = "MMM_WSHOP";          /* fn_801D48DC */
char lbl_8038BF58[] = "MH_BWSHOP";          /* fn_801D48D0 */
char lbl_8038BF64[] = "MH_BWSHOP_CLOSED";   /* fn_801D4798 */
char lbl_8038BF78[] = "MMM_ISHOP";          /* fn_801D478C */
char lbl_8038BF84[] = "MH_BISHOP";          /* fn_801D4780 */
char lbl_8038BF90[] = "MH_BISHOP_CLOSED";   /* fn_801D4648 */
char lbl_8038BFA4[] = "MMM_SSHOP";          /* fn_801D463C */
char lbl_8038BFB0[] = "MH_BSSHOP";          /* fn_801D4630 */
char lbl_8038BFBC[] = "MH_BSSHOP_CLOSED";   /* fn_801D44F8 */
char lbl_8038BFD0[] = "MMM_FSHOP";          /* fn_801D44EC */
char lbl_8038BFDC[] = "MH_BFSHOP";          /* fn_801D44E0 */
char lbl_8038BFE8[] = "MH_BFSHOP_CLOSED";   /* fn_801D43A8 */
char lbl_8038BFFC[] = "MMM_ASSIGN_EXP";     /* fn_801D439C */
char lbl_8038C00C[] = "MMM_EDIT_SKL";       /* fn_801D4344 */
char lbl_8038C01C[] = "MH_BSKILL";          /* fn_801D4338 */
char lbl_8038C028[] = "MH_SAL_EDIT_SKILL_NG"; /* fn_801D41FC */
char lbl_8038C040[] = "MMM_BRESULT";        /* fn_801D41F0 */
char lbl_8038C04C[] = "MH_BRESULT";         /* fn_801D41E4 */
char lbl_8038C058[] = "MMM_DICT";           /* fn_801D4180 */
char lbl_8038C064[] = "MH_BDICT";           /* fn_801D4174 */
char lbl_8038C070[] = "MMM_PCHART";         /* fn_801D4110 */
char lbl_8038C07C[] = "MH_BPCHART";         /* fn_801D4104 */
char lbl_8038C088[] = "shop/shopitem_m.bin"; /* fn_801D2BB0 loads the one of the difficulty */
char lbl_8038C09C[] = "shop/shopitem_h.bin";
char lbl_8038C0B0[] = "shop/shopitem_n.bin";
char lbl_8038C0C4[] = "shop/shopitem_m.bin"; /* fn_801D2AC0 waits for it */
char lbl_8038C0D8[] = "shop/shopitem_h.bin";
char lbl_8038C0EC[] = "shop/shopitem_n.bin";
char lbl_8038C100[] = "E_BaseToken";        /* fn_801D2744 */
char lbl_8038C10C[] = "MESS_COMMON_HELP01"; /* fn_801D2744 */
char lbl_8038C120[] = "MID_FIRST_BASE";     /* fn_801D390C */
char lbl_8038C130[] = "WSHOP_ITEMS_%s";     /* fn_801D36B4 */
char lbl_8038C140[] = "ISHOP_ITEMS_%s";     /* fn_801D35E0 */
char lbl_8038C150[] = "MESS_COMMON_HELP00"; /* fn_801D37D4 */
char lbl_8038C164[] = "MESS_CONFIRM_EXIT_BASE"; /* fn_801D37D4 */
char lbl_8038C17C[] = "MESS_COMMON_HELP01"; /* fn_801D3748 */
char lbl_8038C190[] = "SFX_SYS_SELECT1";    /* fn_801D5878 */
char lbl_8038C1A0[] = "SFX_SYS_CURSOR_WINDOW_MOVE1"; /* fn_801D586C */

/* the short ones (.sdata) */
char lbl_804CA908[] = "MH_BSUP"; /* fn_801D4F60 */
char lbl_804CA910[] = "MH_BFIN"; /* fn_801D492C */
char lbl_804CA918[] = "MH_BEXP"; /* fn_801D4394 */
#pragma push
#pragma explicit_zero_data on /* zeros, but initialised: .sdata, not .sbss */
char lbl_804CA920[] = "";        /* fn_801D2744: help window without text */
#pragma pop
char lbl_804CA928[] = "-\x83\x8f\x83" "C\x83h"; /* fn_801D2744: "-wide" in Shift-JIS */
#endif

static inline BOOL inputBlocked(void) {
    u32 f1 = lbl_804CB700;
    u32 f2 = lbl_804CB700;
    BOOL b = 0;
    if ((f1 & 0x10) && !(f2 & 0x20)) {
        b = 1;
    }
    return b;
}

void fn_801D550C(void* a, MenuProc* m) {
    ItemProc* it = fn_80085EF8(m->items[m->cur]);
    if (inputBlocked()) {
        it->item->v40(m, it);
        return;
    }
    u32 k = lbl_804CB5B8->v48();
    if ((k & 0x400) && fn_801A2224(lbl_8041EB20) == 0) {
        it->item->v30(m, it);
        return;
    }
    if (k & 0x800) {
        m->def->v20(m, it);
        return;
    }
    if (k & 0x1000) {
        it->item->v34(m, it);
        return;
    }
    if (k & 0x2000) {
        m->def->v24(m, it);
        return;
    }
    if (k & 0x10) {
        it->item->v38(m, it);
        return;
    }
    if ((k & 0x4000) && fn_801A2224(lbl_8041EB20) == 0) {
        m->def->v20(m, it);
        return;
    }
    it->item->v40(m, it);
}
}
