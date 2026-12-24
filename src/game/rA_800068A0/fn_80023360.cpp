/* fn_80023360: Sally (battle preparation) menu init: parses the proc's name string into a list of
   (x, y) byte pairs fed to the deploy table lbl_803E7320, starts the child proc lbl_80378968, adds the
   help bar (0x68 widget, id -0x1000, line 2 on), clears three field-config bytes and sets bit 16 of
   the global state word.
   Exact (check_func.py --symbol-map fn_80023360.symbols.json --strict-references).

   The data of the original file (.text 0x80023360-0x80025388) is defined here once, before its first
   function: the other functions of the file only declare what they use. */
#include "game/rA_800068A0/types.h"
#include "game/rA_800068A0/menu_vt.h"
#include "game/helpbar.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80361118) */

extern "C" {
struct SsoStr {
    u32 isLong : 1;
    u32 pad : 31;
    u32 pad4;
    char* ptr;
};
struct Sub2C { u8 pad[0x2C]; u8 b2C; };
struct SallyM { u8 pad[0x40]; SsoStr s; void* p4c; Sub2C* p50; };
struct Fld { u8 pad[0x21]; u8 b21; u8 b22; u8 pad2[5]; u32 w28; };
extern int lbl_803E7320[0x20];
extern u8 lbl_803CAB38[];
extern u32 lbl_804CB700;
extern void* fn_80081050(void*, void*);
extern void fn_8012FC90(void);
extern int fn_8010CF20(const char*, char*);
extern void fn_800CFB34(void*);
#if TARGET_PC
extern FE10_PROTO void fn_800CFC50(void*, int, int, int, p32arg);
#else
extern void fn_800CFC50(void*, int, int, int, int);
#endif
extern Fld* fn_80060728(void*);
extern void* fn_801E5640(void*, int, int);
extern void fn_801E5448(void*, void*);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80378968[];
extern u8 lbl_804CB140;
#else

/* ---- .sbss 0x804CB100-0x804CB148 ---- */

struct Unit;
struct AuxItem { MenuItemVt* vt; };               /* entry of the menu: no data besides its class pointer */
struct AuxMenu { AuxItem** items; MenuVt* vt; };  /* the menu: zero-terminated list of its entries, class pointer */

Unit* lbl_804CB100; /* unit under the map cursor, as fn_800238C8 last saw it */
/* The six entries and the menu, probably local statics of fn_800236AC in the original: a byte that says whether the
   object is built, then the object. */
s8 lbl_804CB104;
AuxItem lbl_804CB108;
s8 lbl_804CB10C;
AuxItem lbl_804CB110;
s8 lbl_804CB114;
AuxItem lbl_804CB118;
s8 lbl_804CB11C;
AuxItem lbl_804CB120;
s8 lbl_804CB124;
AuxItem lbl_804CB128;
s8 lbl_804CB12C;
AuxItem lbl_804CB130;
s8 lbl_804CB134;
AuxMenu lbl_804CB138;
u8 lbl_804CB140; /* 0x80 + index of the entry under the cursor (fn_80024AD8); v24 of the entries tests it */

/* ---- .data 0x80378968-0x80378F68, the names of the processes in .rodata 0x803610E8-0x80361112 ---- */

/* Functions of the scripts; they get the process as argument */
void fn_800231C0(void*);
void fn_800232D0(void*);
void fn_800232FC(void*);
void fn_80023360(SallyM*);
void fn_800235B8(void*);
void fn_800236AC(void*);
void fn_8002386C(void*);
void fn_800238C8(void*);
void fn_80023DCC(void*);
void fn_80023E2C(void*);
void fn_80023FB8(void*);
void fn_80023FEC(void*);
void fn_80024024(void*);
void fn_80024058(void*);
void fn_80024090(void*);
void fn_80024148(void*);
void fn_800241B4(void*);
void fn_8002421C(void*);
void fn_800243D4(void*);
void fn_800243F4(void*);
void fn_800C7FA0(void*);
void fn_801930DC(void*);
void fn_801E58A0(void*);

#pragma push
#pragma pool_strings off /* the names of the processes stand before the pool */
/* The map cursor; fn_80023360 starts it as a child of the next process */
void* lbl_80378968[] = {
    (void*)0x2003, (void*)"BMapAuxiliaryCursorProc", /* name */
    (void*)0x1023,                                   /* the parent does not wait for this process */
    (void*)0x100A,                                   /* wait one frame */
    (void*)0x201A, (void*)fn_800231C0,               /* call every frame */
    0,
};

/* Entries of the menu, from top to bottom */
AuxItem* lbl_80378984[] = {
    &lbl_804CB108, &lbl_804CB110, &lbl_804CB118, &lbl_804CB120, &lbl_804CB128, &lbl_804CB130, 0,
};

/* The preparation screen; fn_800244C4 starts it. Bits 0-15 of a command word are the command, bits 16-31 its argument:
     0x1001 label                              0x2003 name of the process
     0x100A wait one frame                     0x2004 call when the process ends
     0x100C goto                               0x2005 call every frame, after the script
     0x1104 wait for the end of the fade       0x200F call
     0x1200 goto (bits 16-23) if the action    0x2011 goto if the function returns 0
            of the menu (lbl_803CA870 + 0xC)   0x201A call every frame, until it ends the loop or jumps
            is bits 24-31                      0x2103 screen fade: mode (argument), milliseconds
     0x1201 goto if the menu was cancelled
     0x1206 wait for the map camera */
void* lbl_803789A0[] = {
    (void*)0x2003, (void*)"BMapAuxiliaryProc",
    (void*)0x54911001,                 /* a label that no goto uses, here and twice below */
    (void*)0x2004, (void*)fn_800235B8,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x200F, (void*)fn_800232D0, /* requests the files of the screen */
    (void*)0x1206,
    (void*)0x201A, (void*)fn_800232FC, /* waits until they are loaded */
    (void*)0x2005, (void*)fn_801E58A0,
    (void*)0x2011, (void*)fn_800C7FA0,
    (void*)0x00022103, (void*)200,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_80023360,
    (void*)0x00011001,                 /* 1: the menu */
    (void*)0x200F, (void*)fn_800236AC,
    (void*)0x00021201,
    (void*)0x80071200,
    (void*)0x82021200,
    (void*)0x83041200,
    (void*)0x85081200,
    (void*)0x86091200,
    (void*)0x87051200,
    (void*)0x54911001,
    (void*)0x00021001,                 /* 2: look at the map */
    (void*)0x200F, (void*)fn_8002386C,
    (void*)0x00031001,                 /* 3 */
    (void*)0x201A, (void*)fn_800238C8,
    (void*)0x0001100C,
    (void*)0x00041001,                 /* 4: items */
    (void*)0x200F, (void*)fn_80023DCC,
    (void*)0x201A, (void*)fn_80023E2C,
    (void*)0x0001100C,
    (void*)0x00051001,                 /* 5: asks whether to start the battle */
    (void*)0x200F, (void*)fn_80024090,
    (void*)0x00061001,                 /* 6: the answer: goes to 11 or to the label in the process (+0x54) */
    (void*)0x200F, (void*)fn_80024148,
    (void*)0x00071001,                 /* 7: choice of the units */
    (void*)0x200F, (void*)fn_800241B4,
    (void*)0x201A, (void*)fn_8002421C,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x0001100C,
    (void*)0x00081001,                 /* 8: battle status */
    (void*)0x00032103, (void*)50,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80023FB8,
    (void*)0x201A, (void*)fn_80023FEC,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x0001100C,
    (void*)0x00091001,                 /* 9: settings */
    (void*)0x00032103, (void*)50,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80024024,
    (void*)0x201A, (void*)fn_80024058,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x0001100C,
    (void*)0x000A1001,                 /* 10: status screen of a unit */
    (void*)0x200F, (void*)fn_800243D4,
    (void*)0x201A, (void*)fn_800243F4,
    (void*)0x200F, (void*)fn_801930DC,
    (void*)0x54911001,
    (void*)0x000B1001,                 /* 11: end */
    0,
};
#pragma pop

/* Virtual functions of the menu and its entries (from fn_80068EC4 on they belong to other files) */
void fn_8002468C(void);
void fn_800247D4(void);
void fn_8002486C(void);
void fn_800248A8(void);
void fn_800248BC(void);
void fn_800248C8(void);
void fn_800248D4(void);
void fn_80024904(void);
void fn_80024918(void);
void fn_80024924(void);
void fn_80024930(void);
void fn_80024960(void);
void fn_80024974(void);
void fn_80024980(void);
void fn_8002498C(void);
void fn_800249BC(void);
void fn_800249D0(void);
void fn_800249DC(void);
void fn_800249E8(void);
void fn_80024A5C(void);
void fn_80024A64(void);
void fn_80024A70(void);
void fn_80024A7C(void);
void fn_80024AAC(void);
void fn_80024AC0(void);
void fn_80024ACC(void);
void fn_80024AD8(void);
void fn_80024CCC(void);
void fn_80024CD4(void);
void fn_80024D0C(void);
void fn_80024D14(void);
void fn_80024D1C(void);
void fn_80024D2C(void);
void fn_80024D3C(void);
void fn_80024D50(void);
void fn_80024D58(void);
void fn_80024D5C(void);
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
void fn_80024E40(void);
void fn_80024E4C(void);
void fn_80024E58(void);
void fn_80024E64(void);
void fn_80024E70(void);
void fn_80024E78(void);
void fn_80024E80(void);
void fn_80024E90(void);
void fn_80024E98(void);
void fn_80024EA0(void);
void fn_80024EA8(void);
void fn_80024EB4(void);
void fn_80024EBC(void);
void fn_80024EC4(void);
void fn_80024EDC(void);
void fn_80024EE4(void);
void fn_80024EF0(void);
void fn_80068EC4(void);
void fn_80069B0C(void);
void fn_800D4538(void);
void fn_800D4570(void);
void fn_800D45A8(void);
void fn_800D4A10(void);
void fn_800D4CF0(void);
void fn_800D4D68(void);
void fn_800D568C(void);

/* Classes of the entries, last entry first: text, help, usability and the effect of the A button are their own. Like
   the class of the menu they are weak (only inline virtual functions): fn_800236AC reaches them by name. */
__declspec(weak) MenuItemVt lbl_80378B10 = { /* lbl_804CB130: starts the battle */
    0, 0,
    fn_80024E18, fn_800248C8, fn_800248BC, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_800248A8,
    fn_800D568C, fn_8002468C, fn_8002486C, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_800247D4,
};
__declspec(weak) MenuItemVt lbl_80378B68 = { /* lbl_804CB128: settings */
    0, 0,
    fn_80024E18, fn_80024924, fn_80024918, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_80024904,
    fn_800D568C, fn_8002468C, fn_800248D4, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_800247D4,
};
__declspec(weak) MenuItemVt lbl_80378BC0 = { /* lbl_804CB120: battle status */
    0, 0,
    fn_80024E18, fn_80024980, fn_80024974, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_80024960,
    fn_800D568C, fn_8002468C, fn_80024930, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_800247D4,
};
__declspec(weak) MenuItemVt lbl_80378C18 = { /* lbl_804CB118: items */
    0, 0,
    fn_80024E18, fn_800249DC, fn_800249D0, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_800249BC,
    fn_800D568C, fn_8002468C, fn_8002498C, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_800247D4,
};
__declspec(weak) MenuItemVt lbl_80378C70 = { /* lbl_804CB110: positions; always grey, the A button says why */
    0, 0,
    fn_80024E18, fn_80024A70, fn_80024A64, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_80024A5C,
    fn_800D568C, fn_8002468C, fn_800249E8, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_800247D4,
};
__declspec(weak) MenuItemVt lbl_80378CC8 = { /* lbl_804CB108: choice of the units */
    0, 0,
    fn_80024E18, fn_80024ACC, fn_80024AC0, fn_80024E20, fn_80024DFC, fn_80024DE0, fn_80024DD8, fn_80024AAC,
    fn_800D568C, fn_8002468C, fn_80024A7C, fn_80024DD0, fn_80024DC8, fn_80024DC0, fn_80024DB8, fn_80024DB0,
    fn_80024DA8, fn_80024DA0, fn_80069B0C, fn_800247D4,
};

/* Class of the menu lbl_804CB138 */
__declspec(weak) MenuVt lbl_80378D20 = {
    0, 0,
    fn_80024EA8, fn_80024EA0, fn_80024D2C, fn_80024D5C, fn_80024D58, fn_80024D3C, fn_800D4538, fn_800D4570,
    fn_80024E98, fn_80024E90, fn_80024D1C, fn_800D4A10, fn_800D4CF0, fn_800D4D68, fn_80024AD8, fn_80024E80,
    fn_80024EDC, fn_80024D14, fn_80024D0C, fn_80024E78, fn_80024EC4, fn_80024D50, fn_80024CD4, fn_80024CCC,
    fn_80024EBC, fn_80024EB4, fn_80024E70, fn_80024EF0, fn_80024EE4, fn_80024E64, fn_80024E58, fn_80024E4C,
    fn_80024E40, fn_800D45A8, fn_80068EC4,
};

/* Strings of the inline functions: writable, and in the order of the classes, not of the functions that return them */
char lbl_80378DB4[] = "Memory allocation failure"; /* std::string: fn_80024EFC, fn_800250B0 */
char lbl_80378DD0[] = "MMM_SELAUXILIARY";          /* ids of the text and the help of each entry */
char lbl_80378DE4[] = "MH_BSELAUXILIARY";
char lbl_80378DF8[] = "MMM_CHDISPOS";
char lbl_80378E08[] = "MH_BCHDISPOS";
char lbl_80378E18[] = "MH_AUX_CHDISPOS_NG";        /* fn_800249E8 */
char lbl_80378E30[] = "MMM_ITEM_DISPOS";
char lbl_80378E40[] = "MH_BOUTFIT";
char lbl_80378E4C[] = "MMM_SALLYSTAT";
char lbl_80378E5C[] = "MH_BMJKY";
char lbl_80378E68[] = "MMM_SALLYENV";
char lbl_80378E78[] = "MH_BMENV";
char lbl_80378E84[] = "MMM_ENDSALLY";
char lbl_80378E94[] = "MH_BENDSALLY";
char lbl_80378EA8[] = "MESS_CONFIRM_BEGINBTL_AUXILIARY"; /* fn_80024090, fn_80024640 */
char lbl_80378EC8[] = "SFX_SYS_WINDOW_OPEN1";      /* sounds and name of the base class of the menus */
char lbl_80378EE0[] = "SFX_SYS_WINDOW_CLOSE1";
char lbl_80378EF8[] = "DefaultMenu";
char lbl_80378F08[] = "SFX_SYS_SELECT1";
char lbl_80378F18[] = "SFX_SYS_CANCEL1";
char lbl_80378F28[] = "SFX_SYS_MISS1";
char lbl_80378F38[] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
char lbl_80378F58[] = "DefaultMenuItem";           /* name of the base class of the entries */
/* The help text of that class, lbl_80378F68, follows; it is not defined in C (text of the game). */

/* ---- .sdata 0x804CA058-0x804CA064 ---- */

#pragma push
#pragma explicit_zero_data on /* zeros, but initialised: .sdata, not .sbss */
char lbl_804CA058 = 0;     /* the terminators that std::string::replace appends (fn_800250B0) */
char lbl_804CA059 = 0;
char lbl_804CA05C[] = "";  /* first value of the string of the process (fn_800244C4) */
#pragma pop
char lbl_804CA060[] = "N/A"; /* plain name of an entry (fn_80024E18) */

#endif

void fn_80023360(SallyM* p) {
    char buf[0x80];
    int n;
    u8* q;
    int i;
    Sub2C* c;
    lbl_804CB140 = 0;
    lbl_804CB700 &= ~1;
    n = fn_8010CF20(!p->s.isLong ? (char*)&p->s + 1 : p->s.ptr, buf);
    fn_800CFB34(lbl_803E7320);
    q = (u8*)buf;
    for (i = 0; i < n; i++) {
        fn_800CFC50(lbl_803E7320, (s8)q[0], (s8)q[1], 0, 0);
        q += 2;
    }
    c = (Sub2C*)fn_80081050(lbl_80378968, p);
    p->p50 = c;
    c->b2C |= 8;
    {
        HbHelpBar* b = new HbHelpBar(0x316);
        int one = 1;
        HbHelpBar* x;
        b->id = -0x1000;
        b->s.w[3] = one;
        b->a64 = "";
        b->flags |= 0x10;
        b->a60 = 0;
        b->a28 = 8;
        fn_801E5448(p, b);
        x = (HbHelpBar*)fn_801E5640(p, -0x1000, 0);
        if (x != 0) x->a60 = one;
    }
    {
        Fld* f;
        f = fn_80060728(lbl_803CAB38); f->b21 = 0;
        f = fn_80060728(lbl_803CAB38); f->b22 = 0;
        f = fn_80060728(lbl_803CAB38); f->w28 = 0;
    }
    lbl_804CB700 |= 0x10000;
    fn_8012FC90();
}
}
