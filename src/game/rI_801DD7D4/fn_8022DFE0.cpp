/* fn_8022DFE0 (round 19): builds the help bar (0x68 widget, id -0x1000) and the 0x48 funds box of a shop
   screen, sets the help text from the screen data and the text scale (halved in one display mode).
   Exact (check_func.py --symbol-map fn_8022DFE0.symbols.json --strict-references): help bar via game/helpbar.h.
   The process scripts of the forge shop stand before it: they start the .data and .rodata of the link unit. */
#include "game/helpbar.h"
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/forge_shop.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_8038E070[];
void* fn_801E5640(void*, int, int);
const char* fn_800D0864(const char*);
int fn_801E7204(int);
int fn_801E7218(int);
}
struct G3 { WF w; const char* a40; int a44; };
struct Dat { u8 p[0xa0]; const char* xa0; };
struct Sc { u8 p[0x74]; G3* a74; u8 p78[8]; u8 a80; u8 p81[3]; f32 a84; Dat* a88; };

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" {
void fn_8022DFE0(Sc*);
int fn_8002460C(void), fn_80058718(void);
void fn_8022E2D0(void), fn_8022E514(void), fn_8022E590(void), fn_8022E620(void), fn_8022E7A0(void), fn_8022EBB8(void);
void fn_8022EF08(void), fn_8022EF60(void), fn_8022F064(void), fn_8022F1A8(void), fn_8022F570(void), fn_8022F57C(void);
void fn_8022F5F8(void), fn_8022F624(void), fn_8022F67C(void), fn_8022FC44(void), fn_8022FD08(void), fn_80230288(void);
void fn_80230394(void), fn_80230410(void), fn_80230524(void), fn_802305AC(void), fn_80230688(void), fn_802307F4(void);
void fn_80230A34(void), fn_80230E60(void), fn_80230EDC(void), fn_80230FB0(void), fn_80231090(void), fn_80231130(void);
void fn_802311CC(void), fn_8023126C(void), fn_802313D0(void), fn_802315E8(void), fn_802318E0(void), fn_802318EC(void);
void fn_80231AF8(void), fn_80231BE0(void), fn_80231C4C(void), fn_80231DC0(void), fn_80232274(void), fn_8023229C(void);
void fn_80232334(void), fn_80232428(void), fn_80232508(void), fn_80232590(void), fn_8023269C(void), fn_802326F0(void);
void fn_802327A4(void), fn_80232858(void), fn_8023285C(void), fn_802328F8(void), fn_80233000(void), fn_80233324(void);
void fn_802336E8(void), fn_80233824(void), fn_802338A0(void), fn_80233944(void), fn_80233A78(void), fn_80233AF4(void);
void fn_80233BB8(void), fn_80233DB4(void), fn_80233E7C(void), fn_80233F44(void), fn_80234000(void), fn_802340AC(void);
void fn_802341A0(void), fn_80234288(void), fn_8023437C(void), fn_80234454(void), fn_8023445C(void), fn_802344EC(void);
void fn_80234590(void), fn_802345E8(void), fn_80234640(void), fn_802346C8(void), fn_80234884(void);

#pragma push
#pragma pool_strings off /* the names of the tables stand one by one before the pool of the code */
#pragma readonly_strings on
/* Process scripts. A command word has the opcode in bits 0-11, its length in words in bits 12-15 and an argument in the
   high half: 0x1001 label, 0x100A sleep (frames), 0x100B wait (for the frame count of the process or fn_80083B78),
   0x100C goto, 0x1023 let the parent go on, 0x1028 sleep (ms), 0x1104 wait for the fade, 0x1110 wait for the file reads,
   0x2003 name, 0x2004 end callback, 0x2005 callback of every frame, 0x200F call, 0x2010 / 0x2011 goto if the call
   returns true / false, 0x201A call every frame until fn_80083B78, 0x2102 / 0x2103 fade (ms). */

/* The forge shop scene, started by fn_80234888. */
void* lbl_803905A0[] = {
    (void*)0x2003, (void*)"BaseForgeShopProc",
    (void*)0x54911001,
    (void*)0x2004, (void*)fn_802346C8,
    (void*)0x100A,
    (void*)0x1110,
    (void*)0x2005, (void*)fn_80234884,
    (void*)0x22010, (void*)fn_80058718,
    (void*)0x22010, (void*)fn_8002460C,
    (void*)0x11001,
    (void*)0x22103, (void*)300,
    (void*)0x100C,
    (void*)0x21001,
    (void*)0x72102, (void*)300,
    (void*)0x100C,
    /* 0: help bar and title, list of the kinds, welcome */
    (void*)0x1001,
    (void*)0x200F, (void*)fn_8022DFE0,
    (void*)0x41001,
    (void*)0x200F, (void*)fn_8022E2D0,
    (void*)0x1104,
    (void*)0x31001,
    (void*)0x200F, (void*)fn_8022E514,
    (void*)0x200F, (void*)fn_8022E590,
    (void*)0x200F, (void*)fn_8022E620,
    /* 5: kind of weapon */
    (void*)0x51001,
    (void*)0x200F, (void*)fn_8022E7A0,
    (void*)0x61001,
    (void*)0x201A, (void*)fn_8022EBB8,
    (void*)0x71001,
    (void*)0x200F, (void*)fn_8022EF08,
    /* 8: weapon */
    (void*)0x81001,
    (void*)0x200F, (void*)fn_8022EF60,
    (void*)0x91001,
    (void*)0x200F, (void*)fn_8022F064,
    (void*)0xA1001,
    (void*)0x201A, (void*)fn_8022F1A8,
    (void*)0xB1001,
    (void*)0x200F, (void*)fn_8022F570,
    (void*)0x200F, (void*)fn_8022F57C,
    (void*)0x200F, (void*)fn_8022F5F8,
    (void*)0xC1001,
    (void*)0x200F, (void*)fn_8022F624,
    /* D: parameters, price, confirmation */
    (void*)0xD1001,
    (void*)0x200F, (void*)fn_8022F67C,
    (void*)0xE1001,
    (void*)0x200F, (void*)fn_8022FC44,
    (void*)0xF1001,
    (void*)0x201A, (void*)fn_8022FD08,
    (void*)0x200F, (void*)fn_80230288,
    (void*)0x200F, (void*)fn_80230394,
    (void*)0x200F, (void*)fn_80230410,
    (void*)0x201A, (void*)fn_80230524,
    /* 10: coin */
    (void*)0x101001,
    (void*)0x200F, (void*)fn_802305AC,
    (void*)0x111001,
    (void*)0x200F, (void*)fn_80230688,
    (void*)0x121001,
    (void*)0x200F, (void*)fn_802307F4,
    (void*)0x14100C,
    (void*)0x131001,
    (void*)0x200F, (void*)fn_80230A34,
    (void*)0x14100C,
    (void*)0x141001,
    (void*)0x200F, (void*)fn_80230E60,
    (void*)0x200F, (void*)fn_80230EDC,
    /* 15: cards */
    (void*)0x151001,
    (void*)0x200F, (void*)fn_802313D0,
    (void*)0x161001,
    (void*)0x201A, (void*)fn_802315E8,
    (void*)0x171001,
    (void*)0x200F, (void*)fn_802318E0,
    (void*)0x200F, (void*)fn_802318EC,
    (void*)0x200F, (void*)fn_80231AF8,
    (void*)0x181001,
    (void*)0x200F, (void*)fn_80231BE0,
    (void*)0x3201028,
    (void*)0x200F, (void*)fn_80231C4C,
    (void*)0x191001,
    (void*)0x200F, (void*)fn_80231DC0,
    (void*)0x1A1001,
    (void*)0x1F41028,
    (void*)0x200F, (void*)fn_80232428,
    (void*)0x201A, (void*)fn_80232508,
    (void*)0x1B1001,
    (void*)0x200F, (void*)fn_80232590,
    (void*)0x1E100C,
    (void*)0x1C1001,
    (void*)0x200F, (void*)fn_8023269C,
    /* 1D, 1E: name of the weapon */
    (void*)0x1D1001,
    (void*)0x200F, (void*)fn_802326F0,
    (void*)0x1F100C,
    (void*)0x1E1001,
    (void*)0x200F, (void*)fn_802327A4,
    (void*)0x1F100C,
    (void*)0x1F1001,
    (void*)0x200F, (void*)fn_80232858,
    (void*)0x201001,
    (void*)0x200F, (void*)fn_8023285C,
    /* 21: who gets it (25: the chosen unit, 26: the convoy) */
    (void*)0x211001,
    (void*)0x200F, (void*)fn_802328F8,
    (void*)0x221001,
    (void*)0x200F, (void*)fn_80233000,
    (void*)0x231001,
    (void*)0x201A, (void*)fn_80233324,
    (void*)0x251001,
    (void*)0x200F, (void*)fn_802336E8,
    (void*)0x200F, (void*)fn_80233824,
    (void*)0x200F, (void*)fn_802338A0,
    (void*)0x24100C,
    (void*)0x261001,
    (void*)0x200F, (void*)fn_80233944,
    (void*)0x200F, (void*)fn_80233A78,
    (void*)0x200F, (void*)fn_80233AF4,
    (void*)0x24100C,
    (void*)0x241001,
    (void*)0x2EE1028,
    (void*)0x200F, (void*)fn_80233BB8,
    (void*)0x33100C,
    /* 2F, 30: status screens of the unit list */
    (void*)0x2F1001,
    (void*)0x200F, (void*)fn_8023445C,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80234454,
    (void*)0x2F100C,
    (void*)0x301001,
    (void*)0x200F, (void*)fn_802344EC,
    (void*)0x30100C,
    /* 27-2E: refusals (no weapon, no points, no money, inventory full, ...), each back to its step */
    (void*)0x271001,
    (void*)0x201A, (void*)fn_80233DB4,
    (void*)0x5100C,
    (void*)0x281001,
    (void*)0x201A, (void*)fn_80233E7C,
    (void*)0x5100C,
    (void*)0x291001,
    (void*)0x201A, (void*)fn_80233F44,
    (void*)0x9100C,
    (void*)0x2A1001,
    (void*)0x201A, (void*)fn_80234000,
    (void*)0xE100C,
    (void*)0x2B1001,
    (void*)0x201A, (void*)fn_802340AC,
    (void*)0x23100C,
    (void*)0x2C1001,
    (void*)0x201A, (void*)fn_802341A0,
    (void*)0x23100C,
    (void*)0x2E1001,
    (void*)0x201A, (void*)fn_80234288,
    (void*)0x23100C,
    (void*)0x2D1001,
    (void*)0x201A, (void*)fn_8023437C,
    (void*)0x32100C,
    /* 31, 33: thanks; 32: leave */
    (void*)0x311001,
    (void*)0x200F, (void*)fn_80234590,
    (void*)0x32100C,
    (void*)0x331001,
    (void*)0x200F, (void*)fn_802345E8,
    (void*)0x321001,
    (void*)0x201A, (void*)fn_80234640,
    (void*)0x342010, (void*)fn_80058718,
    (void*)0x342010, (void*)fn_8002460C,
    (void*)0x32102, (void*)300,
    (void*)0x1104,
    (void*)0x341001,
    (void*)0x352011, (void*)fn_80058718,
    (void*)0x352011, (void*)fn_8002460C,
    (void*)0x72103, (void*)300,
    (void*)0x1023,
    (void*)0x100A,
    (void*)0x351001,
    0,
};

/* Message names of the shopkeeper Daniel, field a88 of the process (the only shopkeeper with a forge table). */
const char* lbl_80390984[45] = {
    "MESS_FSHOP_DANIEL_WELCOME", "MESS_FSHOP_DANIEL_FADEOUT_FACE", "MESS_FSHOP_DANIEL_THANKS",
    "MESS_FSHOP_DANIEL_ASK_KIND", "MESS_FSHOP_DANIEL_ASK_TYPE", "MESS_FSHOP_DANIEL_ASK_BASE",
    "MESS_FSHOP_DANIEL_ASK_PARAMS", "MESS_FSHOP_DANIEL_ASK_CONFIRM", "MESS_FSHOP_DANIEL_THANKS_NEXT",
    /* 0x24 */
    "MESS_FSHOP_DANIEL_ASK_COIN", "MESS_FSHOP_DANIEL_ASK_COIN_CANCEL", "MESS_FSHOP_DANIEL_ASK_CARD",
    "MESS_FSHOP_DANIEL_ASK_CARD_FACE", "MESS_FSHOP_DANIEL_CARD_CONFIRM", "MESS_FSHOP_DANIEL_CARD_RESULT",
    "MESS_FSHOP_DANIEL_CARD_RESULT_BAD",
    /* 0x40 */
    "MESS_FSHOP_DANIEL_NAMED", "MESS_FSHOP_DANIEL_NAMED_FACE", "MESS_FSHOP_DANIEL_ASK_WHOM",
    "MESS_FSHOP_DANIEL_ASK_WHOM_CONFIRM",
    /* 0x50: refusals, and what follows each */
    "MESS_FSHOP_DANIEL_NOITEM_NG", "MESS_FSHOP_DANIEL_NOITEM_NG_NEXT",
    "MESS_FSHOP_DANIEL_NOPOINT_NG", "MESS_FSHOP_DANIEL_NOPOINT_NG_NEXT",
    "MESS_FSHOP_DANIEL_NOMONEY_NG", "MESS_FSHOP_DANIEL_NOMONEY_NG_NEXT",
    "MESS_FSHOP_DANIEL_ITEMMAX_NG", "MESS_FSHOP_DANIEL_ITEMMAX_NG_NEXT",
    "MESS_FSHOP_DANIEL_CAPACITY_NG", "MESS_FSHOP_DANIEL_CAPACITY_NG_NEXT",
    "MESS_FSHOP_DANIEL_ASK_WAREHOUSE", "MESS_FSHOP_DANIEL_WHMAX_NG", "MESS_FSHOP_DANIEL_WHMAX_NG_NEXT",
    /* 0x84 */
    "MESS_FSHOP_DANIEL_THANKS_ABORT", "MESS_FSHOP_DANIEL_EXIT",
    /* 0x8C: texts of the help bar */
    "MESS_FSHOP_HELP00", "MESS_FSHOP_HELP01", "MESS_FSHOP_HELP02", "MESS_FSHOP_HELP03", "MESS_FSHOP_HELP04",
    "MESS_FSHOP_HELP05", "MESS_FSHOP_HELP06", "MESS_FSHOP_HELP07", "MESS_COMMON_HELP00", "MESS_FSHOP_HELP09",
};

/* The five cards (started by fn_802313D0, fn_802315E8 and fn_80231C4C): they come up one by one, turn over, gather in
   the middle and spread again; or they go away. */
void* lbl_80390A38[] = {
    (void*)0x2003, (void*)"BaseForgeSlideCardProc",
    (void*)0x54911001,
    (void*)0x100A,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_8023126C,
    (void*)0x100B,
    (void*)0x100C,
    (void*)0x11001,
    (void*)0x100B,
    (void*)0x4B01028,
    (void*)0x200F, (void*)fn_802311CC,
    (void*)0x100B,
    (void*)0x21001,
    (void*)0x641028,
    (void*)0x200F, (void*)fn_80231130,
    (void*)0x100B,
    (void*)0x31001,
    (void*)0x641028,
    (void*)0x200F, (void*)fn_80231090,
    (void*)0x41001,
    (void*)0x100B,
    (void*)0x200F, (void*)fn_80230FB0,
    0,
    0,
};

/* Shows what the card changed (started by fn_80232428): fn_80232334 goes to the next parameter while there is one. */
void* lbl_80390AB0[] = {
    (void*)0x2003, (void*)"BaseForgeParamUpProc",
    (void*)0x54911001,
    (void*)0x100A,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_80232334,
    (void*)0x201A, (void*)fn_8023229C,
    (void*)0x100C,
    (void*)0x11001,
    (void*)0x201A, (void*)fn_80232274,
    0,
};
#pragma pop
}
#endif

static inline G3* newG(void) {
    G3* g = (G3*)fn_80079150(0x48);
    if (g != NULL) {
        wfInit(&g->w, 0x14, 0x144, 0xe4, 0x194, 0xd0, 0x50, 0x46, 0x10);
        g->w.vt = lbl_8038E070;
        g->a40 = 0;
        g->a44 = 0;
        ((VO0N*)g)->v2C();
    }
    return g;
}
static inline void setHelp(void* s, const char* t) {
    HbHelpBar* h = (HbHelpBar*)fn_801E5640(s, -0x1000, 0);
    if (h != NULL) h->a64 = t;
}
extern "C" void fn_8022DFE0(Sc* s) {
    {
        HbHelpBar* b = new HbHelpBar;
        b->id = -0x1000;
        b->s.w[3] = 1;
        b->a64 = "";
        b->flags |= 0x10;
        b->a60 = 0;
        b->a28 = 8;
        fn_801E5448(s, b);
    }
    {
        G3* g = newG();
        s->a74 = g;
        if (g != NULL) g->w.rc++;
    }
    s->a74->w.id = 5;
    s->a74->w.a28 = 8;
    s->a74->a40 = fn_800D0864("MJID_FSHOP");
    s->a74->a44 = fn_801E7204(s->a80);
    fn_801E5448(s, s->a74);
    setHelp(s, s->a88->xa0);
    s->a84 = 1.0f;
    if (fn_801E7218(silverCardItem())) s->a84 *= 0.5f;
}
