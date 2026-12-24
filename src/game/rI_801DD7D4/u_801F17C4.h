#ifndef U_801F17C4_H
#define U_801F17C4_H
/* The outfit screen (equipment, trade and convoy, in the base and in the battle preparations), 0x801F17C4-0x802007A8:
   its menus, process scripts, two member pointers and a variable, which come before the code of the original translation
   unit. The order here is that of the DOL (.data 0x8038D200-0x8038D6D0, .sbss 0x804CBE48-0x804CBF00, .rodata from
   0x8036EFE8); the rest of the unit's data is in fn_801FFCBC.cpp. This header defines data, so only files whose
   functions are all in that unit include it. Names are guesses. */
#include "game/rI_801DD7D4/types.h"

void* operator new(unsigned long);

/* In a namespace, because the other files of the unit declare or define these names with other types. */
namespace outfit {
extern "C" {
/* class tables of the menus and their commands (fn_801FFCBC.cpp); the menu base class is lbl_8038C8A8 */
extern u8 lbl_8038C8A8[];
extern void* lbl_8038D748[22];
extern void* lbl_8038D7A0[22];
extern void* lbl_8038D7F8[22];
extern void* lbl_8038D850[22];
extern void* lbl_8038D8A8[22];
extern void* lbl_8038D900[22];
extern void* lbl_8038D958[22];
extern void* lbl_8038D9B0[22];
extern void* lbl_8038DA08[42];
extern void* lbl_8038DAB0[43];
extern void* lbl_8038DB60[22];
extern void* lbl_8038DBB8[22];
}

/* A menu command has no data of its own, only its class. */
struct Command {
    void* vt;
    Command(void** cls) { vt = cls; }
};
/* The commands that use the convoy keep the reason why they are greyed out (fn_801FC680, fn_801FD518, fn_801FD690). */
struct ConvoyCommand {
    void* vt;
    s8 reason;
    ConvoyCommand(void** cls) { vt = cls; }
};

/* Menu: the commands (null-terminated list), the class, the place and the look. */
struct Menu {
    void** cmds;
    void* vt;
    s16 x, y, w, h;
    s16 x10, x12, x14, x16;
    f32 x18;
    s16 x1c, x1e;
    Menu(void** list, int x_, int y_, int w_, int h_, int a, int b, int c, int d, f32 e) {
        cmds = list;
        vt = lbl_8038C8A8;
        x = x_;
        y = y_;
        w = w_;
        h = h_;
        x10 = a;
        x12 = b;
        x14 = c;
        x16 = d;
        x18 = e;
        x1c = 0x20;
        x1e = 4;
    }
};
struct ConvoyMenu : public Menu {
    ConvoyMenu(void** list) : Menu(list, 0x31, 0x13, 0xf4, 0x20, 0, 4, 0, 0, 10.0f) { vt = lbl_8038DAB0; }
};

/* The menu of the convoy (fn_801F977C): store, check. */
static inline Menu* newConvoyMenu() {
    static ConvoyCommand store(lbl_8038DBB8);
    static ConvoyCommand check(lbl_8038DB60);
    static void* cmds[] = { &store, &check, 0 };
    return new ConvoyMenu(cmds);
}

/* The menu of a unit (fn_801F243C): trade, item list, convoy, store all, equip, unequip, use, drop. The battle
   preparations and the base have one each, with the same commands. */
struct ItemMenu : public Menu {
    s16 x20;
    ItemMenu(void** list) : Menu(list, 0, 0, 0x80, 0, 2, 0xc, 0x10, 0, 0.0f) {
        x20 = 2;
        vt = lbl_8038DA08;
    }
};
static inline Menu* newSallyItemMenu() {
    static Command trade(lbl_8038D9B0);
    static Command list(lbl_8038D958);
    static Command convoy(lbl_8038D900);
    static ConvoyCommand storeAll(lbl_8038D8A8);
    static Command equip(lbl_8038D850);
    static Command unequip(lbl_8038D7F8);
    static Command use(lbl_8038D7A0);
    static Command drop(lbl_8038D748);
    static void* cmds[] = { &trade, &list, &convoy, &storeAll, &equip, &unequip, &use, &drop, 0 };
    return new ItemMenu(cmds);
}
static inline Menu* newBaseItemMenu() {
    static Command trade(lbl_8038D9B0);
    static Command list(lbl_8038D958);
    static Command convoy(lbl_8038D900);
    static ConvoyCommand storeAll(lbl_8038D8A8);
    static Command equip(lbl_8038D850);
    static Command unequip(lbl_8038D7F8);
    static Command use(lbl_8038D7A0);
    static Command drop(lbl_8038D748);
    static void* cmds[] = { &trade, &list, &convoy, &storeAll, &equip, &unequip, &use, &drop, 0 };
    return new ItemMenu(cmds);
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
/* called by the scripts below; only their addresses matter here */
int fn_8002460C(void); int fn_80058718(void);
void fn_801E58A0(void); void fn_801F17C4(void); void fn_801F19A0(void); void fn_801F1FB0(void); void fn_801F2228(void);
void fn_801F243C(void); void fn_801F2954(void); void fn_801F37BC(void); void fn_801F3A3C(void); void fn_801F3CE8(void);
void fn_801F3D28(void); void fn_801F4148(void); void fn_801F41E4(void); void fn_801F4850(void); void fn_801F56C4(void);
void fn_801F5A40(void); void fn_801F5A44(void); void fn_801F6490(void); void fn_801F654C(void); void fn_801F69A4(void);
void fn_801F6C54(void); void fn_801F7074(void); void fn_801F7110(void); void fn_801F72E8(void); void fn_801F72F0(void);
void fn_801F7388(void); void fn_801F76C4(void); void fn_801F77F0(void); void fn_801F77F8(void); void fn_801F7890(void);
void fn_801F7BD0(void); void fn_801F7CCC(void); void fn_801F7F70(void); void fn_801F8088(void); void fn_801F8394(void);
void fn_801F84E4(void); void fn_801F85C0(void); void fn_801F86B8(void); void fn_801F8798(void); void fn_801F9030(void);
void fn_801F977C(void); void fn_801F98A0(void); void fn_801F9938(void); void fn_801F9948(void); void fn_801F99A0(void);
void fn_801FA160(void); void fn_801FA508(void); void fn_801FA5D8(void); void fn_801FA618(void); void fn_801FA670(void);
void fn_801FA9BC(void); void fn_801FAC44(void); void fn_801FAD10(void); void fn_801FAE6C(void); void fn_801FAE74(void);
void fn_801FAF74(void); void fn_801FB048(void); void fn_801FB0FC(void); void fn_801FB194(void); void fn_801FB560(void);
void fn_801FB668(void); void fn_801FB758(void); void fn_801FB7E8(void); void fn_801FB7F0(void); void fn_801FB8A8(void);
void fn_801FB96C(void); void fn_801FBA18(void); void fn_801FBA24(void); void fn_801FBA8C(void); void fn_801FBB34(void);
void fn_801FBBC8(void); void fn_801FBC30(void); void fn_801FBC34(void); void fn_801FDBB0(void);

/* Process scripts, one command per line. A command is a word, with an argument in its high half, and its operand:
     0x2003 name of the process            0x100A wait a frame
     0x2004 called when the process ends   0x2102, 0x2103 fade the screen (kind, time)
     0x2005 called every frame             0x1104 wait for the fade
     0x1001 label                          0x1201 goto if the menu was cancelled
     0x100C goto                           0x1200 goto if this command of the menu was chosen: its number, from 0x80 on,
     0x2010 goto if the function is true          in the high byte and the label in the low one
     0x2011 goto if it is false            0x1023 stop blocking the parent process
     0x200F call                           0 end
     0x201A call every frame until the function moves on (fn_80083B78, or fn_80083DC4 to go to a label) */
#pragma push
#pragma pool_strings off
#pragma readonly_strings on /* the names are objects of their own in .rodata */
/* the screen (created by fn_801FBE14, and by fn_801FBF64, which goes to label 0x1D) */
void* lbl_8038D254[261] = {
    (void*)0x2003, (void*)"BaseOutfitProc",
    (void*)0x2004, (void*)fn_801FBC34,
    (void*)0x100A,
    (void*)0x2005, (void*)fn_801E58A0,
    (void*)0x22010, (void*)fn_80058718, /* in the battle preparations */
    (void*)0x22010, (void*)fn_8002460C,
    (void*)0x11001,
    (void*)0x22103, (void*)300,
    (void*)0x100C,
    (void*)0x21001,
    (void*)0x72102, (void*)300,
    (void*)0x100C,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_801F17C4, /* help bar */
    (void*)0x31001,
    (void*)0x200F, (void*)fn_801F19A0, /* widgets of the unit list */
    (void*)0x41001,
    (void*)0x200F, (void*)fn_801F1FB0,
    (void*)0x1104,
    (void*)0x51001, /* choose a unit */
    (void*)0x201A, (void*)fn_801F2228,
    (void*)0x61001,
    (void*)0x200F, (void*)fn_801F243C, /* menu of the unit */
    (void*)0x71001,
    (void*)0x41201,
    (void*)0x80091200, /* trade */
    (void*)0x810D1200, /* item list */
    (void*)0x821E1200, /* convoy */
    (void*)0x83281200, /* store all */
    (void*)0x86191200, /* use */
    (void*)0x872A1200, /* drop */
    (void*)0x54911001,
    (void*)0x91001, /* trade: choose the other unit, then the items */
    (void*)0x200F, (void*)fn_801F2954,
    (void*)0xA1001,
    (void*)0x200F, (void*)fn_801F37BC,
    (void*)0xB1001,
    (void*)0x201A, (void*)fn_801F3A3C,
    (void*)0x32102, (void*)300,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801F3CE8,
    (void*)0x201A, (void*)fn_801F3D28,
    (void*)0x22103, (void*)300,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801F4148,
    (void*)0xC1001,
    (void*)0x200F, (void*)fn_801F41E4,
    (void*)0x6100C,
    (void*)0xD1001, /* the items of all units and of the convoy, to swap one */
    (void*)0x200F, (void*)fn_801F4850,
    (void*)0xE1001,
    (void*)0x200F, (void*)fn_801F56C4,
    (void*)0xF1001,
    (void*)0x200F, (void*)fn_801F5A40,
    (void*)0x201A, (void*)fn_801F5A44,
    (void*)0x101001,
    (void*)0x200F, (void*)fn_801F6490,
    (void*)0x201A, (void*)fn_801F654C,
    (void*)0x111001,
    (void*)0x32102, (void*)300,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801F69A4,
    (void*)0x201A, (void*)fn_801F6C54,
    (void*)0x22103, (void*)300,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801F7074,
    (void*)0x121001,
    (void*)0x200F, (void*)fn_801F7110,
    (void*)0x6100C,
    (void*)0x1E1001, /* convoy */
    (void*)0x200F, (void*)fn_801F9030,
    (void*)0x1F1001,
    (void*)0x200F, (void*)fn_801F977C, /* convoy menu */
    (void*)0x21100C,
    (void*)0x201001,
    (void*)0x200F, (void*)fn_801F98A0,
    (void*)0x21100C,
    (void*)0x211001,
    (void*)0x291201,
    (void*)0x80221200, /* check */
    (void*)0x81251200, /* store */
    (void*)0x54911001,
    (void*)0x221001, /* check the convoy */
    (void*)0x200F, (void*)fn_801F9938,
    (void*)0x231001,
    (void*)0x200F, (void*)fn_801F9948,
    (void*)0x201A, (void*)fn_801F99A0,
    (void*)0x200F, (void*)fn_801FA160,
    (void*)0x23100C,
    (void*)0x241001,
    (void*)0x200F, (void*)fn_801FA508,
    (void*)0x20100C,
    (void*)0x251001, /* store items in the convoy */
    (void*)0x200F, (void*)fn_801FA5D8,
    (void*)0x261001,
    (void*)0x200F, (void*)fn_801FA618,
    (void*)0x201A, (void*)fn_801FA670,
    (void*)0x200F, (void*)fn_801FA9BC,
    (void*)0x26100C,
    (void*)0x271001,
    (void*)0x200F, (void*)fn_801FAC44,
    (void*)0x20100C,
    (void*)0x291001, /* leave the convoy */
    (void*)0x200F, (void*)fn_801FAD10,
    (void*)0x6100C,
    (void*)0x281001, /* store all items */
    (void*)0x200F, (void*)fn_801FAE6C,
    (void*)0x200F, (void*)fn_801FAE74,
    (void*)0x200F, (void*)fn_801FAF74,
    (void*)0x7100C,
    (void*)0x131001, /* equip */
    (void*)0x200F, (void*)fn_801F72E8,
    (void*)0x200F, (void*)fn_801F72F0,
    (void*)0x141001,
    (void*)0x201A, (void*)fn_801F7388,
    (void*)0x151001,
    (void*)0x200F, (void*)fn_801F76C4,
    (void*)0x7100C,
    (void*)0x161001, /* unequip */
    (void*)0x200F, (void*)fn_801F77F0,
    (void*)0x200F, (void*)fn_801F77F8,
    (void*)0x171001,
    (void*)0x201A, (void*)fn_801F7890,
    (void*)0x181001,
    (void*)0x200F, (void*)fn_801F7BD0,
    (void*)0x7100C,
    (void*)0x191001, /* use */
    (void*)0x200F, (void*)fn_801F7CCC,
    (void*)0x200F, (void*)fn_801F7F70,
    (void*)0x1A1001,
    (void*)0x201A, (void*)fn_801F8088,
    (void*)0x200F, (void*)fn_801F8394,
    (void*)0x200F, (void*)fn_801F84E4,
    (void*)0x1B1001,
    (void*)0x200F, (void*)fn_801F85C0,
    (void*)0x1C1001,
    (void*)0x200F, (void*)fn_801F86B8,
    (void*)0x6100C,
    (void*)0x1D1001, /* the screen again after an item was used (fn_801FBF64) */
    (void*)0x2005, (void*)fn_801E58A0,
    (void*)0x22103, (void*)300,
    (void*)0x200F, (void*)fn_801F17C4,
    (void*)0x200F, (void*)fn_801F8798,
    (void*)0x1B100C,
    (void*)0x2A1001, /* drop */
    (void*)0x200F, (void*)fn_801FB048,
    (void*)0x200F, (void*)fn_801FB0FC,
    (void*)0x2B1001,
    (void*)0x201A, (void*)fn_801FB194,
    (void*)0x200F, (void*)fn_801FB560,
    (void*)0x200F, (void*)fn_801FB668,
    (void*)0x2C1001,
    (void*)0x200F, (void*)fn_801FB758,
    (void*)0x7100C,
    (void*)0x2D1001, /* after the information on a unit (fn_801E6C44) */
    (void*)0x200F, (void*)fn_801FB7F0,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801FB7E8,
    (void*)0x2D100C,
    (void*)0x2E1001, /* after the list of units (fn_801E6D50) */
    (void*)0x200F, (void*)fn_801FB8A8,
    (void*)0x2E100C,
    (void*)0x311001, /* close the screen */
    (void*)0x2F2010, (void*)fn_80058718,
    (void*)0x2F2010, (void*)fn_8002460C,
    (void*)0x32103, (void*)300,
    (void*)0x1104,
    (void*)0x2F1001,
    (void*)0x200F, (void*)fn_801FBC30,
    (void*)0x302011, (void*)fn_80058718,
    (void*)0x302011, (void*)fn_8002460C,
    (void*)0x72103, (void*)300,
    (void*)0x1023,
    (void*)0x100A,
    (void*)0x301001,
    0,
};
/* changes the shape of the unit whose amulet (item flag 0x100) was equipped, taken off or dropped (fn_801F7388,
   fn_801F7890, fn_801FB560) */
void* lbl_8038D668[10] = {
    (void*)0x2003, (void*)"AmulMetamorDesc",
    (void*)0x200F, (void*)fn_801FB96C,
    (void*)0x200F, (void*)fn_801FBA18,
    (void*)0x200F, (void*)fn_801FBA24,
    (void*)0x311001,
    0,
};
/* the same after a trade, for both units (fn_801F3D28, fn_801F43E0, fn_801F6C54, fn_801FA9BC, fn_801FAE74) */
void* lbl_8038D690[10] = {
    (void*)0x2003, (void*)"AmulMetamorForTradeDesc",
    (void*)0x200F, (void*)fn_801FBA8C,
    (void*)0x200F, (void*)fn_801FBB34,
    (void*)0x200F, (void*)fn_801FBBC8,
    (void*)0x311001,
    0,
};
#pragma pop
}

/* a pointer to member function: a virtual one has its vtable offset, any other -1 and the function */
struct MemFn { int delta; int vtOffset; void* fn; };
extern "C" {
MemFn lbl_8038D6B8 = { 0, -1, (void*)fn_801FDBB0 }; /* fn_801F2954: empties a list of the item list */
MemFn lbl_8038D6C4 = { 0, 0x60, 0 };                /* fn_801F2954: turns the page of the item list (fn_801FE520) */

int lbl_804CBEF8; /* page (item category) the item list was last on (fn_801FE5D4, fn_801FE5E8) */
}
#endif
} /* namespace outfit */
#endif
