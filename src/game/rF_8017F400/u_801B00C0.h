/* The tutorial menu ("E_TutorialMenu", 0x801B00C0..0x801B486C): the types, the variables (.sbss 0x804CB9B8..0x804CB9CC,
 * the order of the definitions is their order in memory) and the tables of file names (.rodata 0x8036D938..0x8036DC90)
 * that the per-function files of this original file share. It defines data, so only files whose functions are all in this
 * unit include it. Names are guesses. */
#ifndef RF_8017F400_U_801B00C0_H
#define RF_8017F400_U_801B00C0_H
#include "game/rF_8017F400/types.h"

/* A record of the table TUT_DATA: one tutorial. */
struct TutEntry {
    s8 id;            /* 0x00: bit in the save's sets of known (+0xDC) and seen (+0xF0) tutorials; < 0: none */
    s8 category;      /* 0x01: index into TUT_CATEGORY */
    s8 chapter;       /* 0x02: index into TUT_CHAPTER */
    s8 order;         /* 0x03: sort key of the lists by category (inside one) and by initial */
    s8 initial;       /* 0x04: index into TUT_INITIAL */
    u8 pad5[7];
    const char* name; /* 0x0C: message name */
    const char* x10;  /* 0x10, 0x14: scripts that fn_801B1EE4 loads; without them the tutorial cannot be shown */
    const char* x14;
};

/* std::list<TutEntry*> */
struct TutNode {
    TutNode* prev;
    TutNode* next;
    TutEntry* val;
};
struct TutList {
    u32 size;
    TutNode* last; /* 0x04: the end node starts here (it has no value) */
    TutNode* first;
};

/* The scroll bar (made by fn_80179660). */
struct VPad { u8 pad[0x28]; };
class VWin : public VPad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void destroy(int);
};

/* The menu's data, 0x6C bytes: made by fn_801B39C4 and fn_801B3A30, which keep it at +0x30 of the process too. */
struct TutMenu {
    void* arch;              /* 0x00: the pictures, window/tutmenu/... (loaded by fn_800068A0) */
    void* data;              /* 0x04: the tables, Tutorial/... */
    const char** chapters;   /* 0x08: TUT_CHAPTER */
    const char** categories; /* 0x0C: TUT_CATEGORY */
    const char** initials;   /* 0x10: TUT_INITIAL */
    VWin* bar;               /* 0x14 */
    TutList* list;           /* 0x18 */
    int x1C;                 /* 0x1C, 0x20: position of the menu */
    int x20;
    int x24;                 /* 0x24: tab (0 by chapter, 1 by category, 2 by initial) */
    int x28;                 /* 0x28: where the cursor is (0 tabs, 1 headings, 2 tutorials) */
    int x2C;                 /* 0x2C: its row */
    int x30;                 /* 0x30: frames left of the scroll move, 0x34: its length */
    int x34;
    int x38;                 /* 0x38: scroll position (32 a row), 0x3C: as drawn, 0x40, 0x44: start and end of the move */
    int x3C;
    int x40;
    int x44;
    int x48;                 /* 0x48: frames left of the cursor's move (of 4) */
    int x4C;                 /* 0x4C, 0x50: cursor as drawn, 0x54, 0x58: start and 0x5C, 0x60: end of the move */
    int x50;
    int x54;
    int x58;
    int x5C;
    int x60;
    int x64;                 /* 0x64: y of the bar behind the chosen tutorial, 0x68: how far it is open (0..1) */
    f32 x68;
};

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_804CB9B8;
extern TutMenu* lbl_804CB9BC;
extern int lbl_804CB9C0;
extern int lbl_804CB9C4;
extern int lbl_804CB9C8;
#else
void* lbl_804CB9B8;    /* the menu's process */
TutMenu* lbl_804CB9BC; /* its data */
int lbl_804CB9C0;      /* tab, row and scroll position when a tutorial was opened (fn_801B1B10), for fn_801B0530 */
int lbl_804CB9C4;
int lbl_804CB9C8;
#endif

typedef struct Lang {
    u8 pad[0x1BC8];
    u8 lang;
} Lang;

typedef struct Save {
    u8 pad[0x11];
    u8 x11;
} Save;

extern u8 lbl_803CAB38[];
extern Lang* fn_8024BC94(void);
extern Save* fn_80060728(void* p);
extern int fn_801D09F0(void);
}

#pragma push
#pragma pool_strings off /* each file name is an object of its own in .rodata, in front of its table */
#pragma readonly_strings on
/* File of the menu's tables, by difficulty (the save's +0x11) and language (lbl_8036DA88). */
static inline const char* TutDataPath(void) {
    const char* path[5][6] = {
        { "Tutorial/tut_data_n.bin", "Tutorial/tut_data_n_en.bin", "Tutorial/tut_data_n_de.bin",
          "Tutorial/tut_data_n_fr.bin", "Tutorial/tut_data_n_es.bin", "Tutorial/tut_data_n_it.bin" },
        { "Tutorial/tut_data_h.bin", "Tutorial/tut_data_h_en.bin", "Tutorial/tut_data_h_de.bin",
          "Tutorial/tut_data_h_fr.bin", "Tutorial/tut_data_h_es.bin", "Tutorial/tut_data_h_it.bin" },
        { "Tutorial/tut_data_h.bin", "Tutorial/tut_data_h_en.bin", "Tutorial/tut_data_h_de.bin",
          "Tutorial/tut_data_h_fr.bin", "Tutorial/tut_data_h_es.bin", "Tutorial/tut_data_h_it.bin" },
        { "Tutorial/tut_data_n.bin", "Tutorial/tut_data_n_en.bin", "Tutorial/tut_data_n_de.bin",
          "Tutorial/tut_data_n_fr.bin", "Tutorial/tut_data_n_es.bin", "Tutorial/tut_data_n_it.bin" },
    };
    int lang = (s8)fn_8024BC94()->lang;
    return path[fn_80060728(lbl_803CAB38)->x11][lang];
}

/* File of the menu's pictures, by language and screen width (fn_801D09F0: wide) (lbl_8036DC60). */
static inline const char* TutPicPath(void) {
    const char* path[6][2] = {
        { "window/tutmenu/tutmenu.cms", "window/tutmenu/tutmenu_en_w.cms" },
        { "window/tutmenu/tutmenu_en.cms", "window/tutmenu/tutmenu_en_w.cms" },
        { "window/tutmenu/tutmenu_de.cms", "window/tutmenu/tutmenu_de_w.cms" },
        { "window/tutmenu/tutmenu_fr.cms", "window/tutmenu/tutmenu_fr_w.cms" },
        { "window/tutmenu/tutmenu_es.cms", "window/tutmenu/tutmenu_es_w.cms" },
        { "window/tutmenu/tutmenu_it.cms", "window/tutmenu/tutmenu_it_w.cms" },
    };
    int wide = fn_801D09F0();
    return path[(s8)fn_8024BC94()->lang][wide];
}
#pragma pop

#endif
