/* fn_80205778 and fn_80205AE4: create the weapon shop and the item shop screens and fill their stock.
   The tables of both screens (.data 0x8038E758..0x8038F428 and .rodata 0x8036FC88..0x803711E8) are here too, because the
   original translation unit starts with them. The original looks like one class template, BaseWeaponItemShopProc, with an
   instance for each shop: every table exists twice, the item shop's first, and the strings of both are the same objects.
   That is why the tables are weak: the code then names each one instead of going through the start of the section. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off
extern "C" {
/* One line of a stock: x4 is set for an item that is sold only once; x5 is then its bit in the save data. */
typedef struct Ent { const char* name; u8 x4; u8 x5; } Ent;

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern char lbl_8038EEB0[];
extern char lbl_8038F110[], lbl_8038F194[], lbl_8038F218[], lbl_8038F29C[], lbl_8038F320[], lbl_8038F3A4[];
extern char lbl_803711D0[], lbl_80371188[], lbl_8036FD70[], lbl_8036FD08[];
extern char lbl_8038E938[], lbl_8038EB98[], lbl_8038EC1C[], lbl_8038ECA0[], lbl_8038ED24[], lbl_8038EDA8[], lbl_8038EE2C[];
#else
/* ---- virtual tables: two zero words (no RTTI), then the functions, the destructor first ---- */
typedef void (*VFunc)(void);
void fn_801D5884(void), fn_801D588C(void), fn_801E159C(void), fn_801E17FC(void), fn_801E1858(void), fn_801E1B58(void);
void fn_801E1B68(void), fn_801E1B70(void), fn_801E1B78(void), fn_801E1B80(void), fn_801E1BB0(void), fn_801E2424(void);
void fn_801E2924(void), fn_801E2DF4(void), fn_801E2DF8(void), fn_801E2DFC(void), fn_801E30C8(void), fn_801E31D4(void);
void fn_801EBDCC(void), fn_801EBDD4(void), fn_801EBDF0(void), fn_801EBDF8(void), fn_801ECEC0(void), fn_801ECF24(void);
void fn_801EDF9C(void), fn_801EE018(void), fn_801EE0F0(void), fn_801EE144(void), fn_801EE214(void), fn_801EE240(void);
void fn_801EE298(void), fn_801EE904(void), fn_801EEC20(void), fn_801EEE44(void), fn_801EEFA4(void), fn_801EF020(void);
void fn_801EF0F8(void), fn_801EF14C(void), fn_801EF21C(void), fn_801EF248(void), fn_801EF2A0(void), fn_801EF90C(void);
void fn_801EFC28(void), fn_801EFE4C(void);
void fn_80211320(void), fn_80211384(void), fn_802113A0(void), fn_802113E0(void), fn_802113FC(void), fn_8021143C(void);
void fn_8021147C(void), fn_802114BC(void), fn_802117F8(void), fn_80211B98(void), fn_80211D1C(void), fn_80211D2C(void);
void fn_80211EA4(void), fn_80211EB4(void), fn_80212060(void), fn_80212070(void), fn_802121E8(void), fn_80212498(void);
/* the box with the number of free places in the convoy (fn_80208C98, fn_8020E250 and, in another unit, fn_8022DFE0) */
__declspec(weak) VFunc lbl_8038E758[20] = {
    0, 0, fn_80212498, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_801E17FC, fn_801E2DF4, fn_801E2DF8,
    fn_801E2DFC, fn_801E1BB0, fn_801E1B80, fn_801E1B68, fn_801E1B78, fn_801E1B58, fn_801E159C, fn_801E1B70, fn_801E1858,
    fn_80211320,
};
/* item shop: ItemShopHead, ItemShopHeadBase and ItemShopListBase of shop_lists.h. The last one is abstract: its pure
   virtual functions and its destructor are zero. */
__declspec(weak) VFunc lbl_8038E7A8[12] = {
    0, 0, fn_8021143C, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_802114BC, fn_80211D1C, fn_80211D2C,
    fn_80211EA4, fn_80211384,
};
__declspec(weak) VFunc lbl_8038E7D8[12] = {
    0, 0, fn_802113A0, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_80211B98, fn_80211D1C, fn_80211D2C,
    fn_80211EA4, fn_80211384,
};
__declspec(weak) VFunc lbl_8038E808[26] = {
    0, 0, 0, fn_801E30C8, fn_801E31D4, fn_801E2424, fn_801E2924, fn_801EE298, fn_801EE904, fn_801EEC20, fn_801EEE44,
    0, 0, 0, 0, fn_801EBDF8, fn_801EBDF0, fn_801ECEC0, fn_801EDF9C, fn_801EE018, fn_801EE0F0, fn_801EE144, fn_801EE214,
    fn_801EE240, 0, 0,
};
/* weapon shop: WeaponShopHead, WeaponShopHeadBase and WeaponShopListBase */
__declspec(weak) VFunc lbl_8038E870[12] = {
    0, 0, fn_8021147C, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_802117F8, fn_80212060, fn_80212070,
    fn_802121E8, fn_802113E0,
};
__declspec(weak) VFunc lbl_8038E8A0[12] = {
    0, 0, fn_802113FC, fn_801D588C, fn_801D5884, fn_801E2424, fn_801E2924, fn_80211EB4, fn_80212060, fn_80212070,
    fn_802121E8, fn_802113E0,
};
__declspec(weak) VFunc lbl_8038E8D0[26] = {
    0, 0, 0, fn_801E30C8, fn_801E31D4, fn_801E2424, fn_801E2924, fn_801EF2A0, fn_801EF90C, fn_801EFC28, fn_801EFE4C,
    0, 0, 0, 0, fn_801EBDD4, fn_801EBDCC, fn_801ECF24, fn_801EEFA4, fn_801EF020, fn_801EF0F8, fn_801EF14C, fn_801EF21C,
    fn_801EF248, 0, 0,
};

/* ---- scripts, stocks and message names ---- */
/* conditions: one of the two processes of the battle preparations (BMapSallyProc, BMapAuxiliaryProc) is running */
int fn_80058718(void), fn_8002460C(void);
/* steps of the item shop */
void fn_80205E50(void), fn_8020616C(void), fn_80206310(void), fn_80206C1C(void), fn_80206E14(void), fn_80207670(void);
void fn_80207C50(void), fn_80207EEC(void), fn_80208264(void), fn_802082E8(void), fn_80208388(void), fn_80208844(void);
void fn_80208A04(void), fn_80208A84(void), fn_80208B08(void), fn_80208C00(void), fn_80208C98(void), fn_80209450(void);
void fn_80209768(void), fn_80209C70(void), fn_80209DAC(void), fn_80209E28(void), fn_8020A314(void), fn_8020A448(void);
void fn_8020A4C4(void), fn_8020A93C(void), fn_8020AC0C(void), fn_8020AD10(void), fn_8020ADD8(void), fn_8020AE94(void);
void fn_8020AF5C(void), fn_8020B034(void), fn_8020B03C(void), fn_8020B0CC(void), fn_8020B170(void), fn_8020B1C8(void);
void fn_8020B250(void), fn_8020B404(void);
/* steps of the weapon shop */
void fn_8020B408(void), fn_8020B724(void), fn_8020B8C8(void), fn_8020C1D4(void), fn_8020C3CC(void), fn_8020CC28(void);
void fn_8020D208(void), fn_8020D4A4(void), fn_8020D81C(void), fn_8020D8A0(void), fn_8020D940(void), fn_8020DDFC(void);
void fn_8020DFBC(void), fn_8020E03C(void), fn_8020E0C0(void), fn_8020E1B8(void), fn_8020E250(void), fn_8020EA08(void);
void fn_8020ED20(void), fn_8020F228(void), fn_8020F364(void), fn_8020F3E0(void), fn_8020F8CC(void), fn_8020FA00(void);
void fn_8020FA7C(void), fn_8020FEF4(void), fn_802101C4(void), fn_802102C8(void), fn_80210390(void), fn_8021044C(void);
void fn_80210514(void), fn_802105EC(void), fn_802105F4(void), fn_80210684(void), fn_80210728(void), fn_80210780(void);
void fn_80210808(void), fn_802109BC(void);

/* Commands of a process script. A word has the opcode in bits 0-11, the length of the command in words in bits 12-15 and
   an argument in the upper half; operands follow it. The names are guesses. A step goes to a label with fn_80083DC4 and
   ends its PS_LOOP with fn_80083B78. */
#define PS_CMD(op, arg) ((void*)(((arg) << 16) | (op)))
#define PS_NAME(s) PS_CMD(0x2003, 0), (void*)(s)          /* name of the process */
#define PS_ON_END(f) PS_CMD(0x2004, 0), (void*)(f)        /* called when the process ends */
#define PS_ON_IDLE(f) PS_CMD(0x2005, 0), (void*)(f)       /* called every frame, after the script */
#define PS_LABEL(n) PS_CMD(0x1001, n)
#define PS_GOTO(n) PS_CMD(0x100C, n)
#define PS_GOTO_IF(n, f) PS_CMD(0x2010, n), (void*)(f)    /* goto n if f returns nonzero */
#define PS_GOTO_IFNOT(n, f) PS_CMD(0x2011, n), (void*)(f) /* goto n if f returns zero */
#define PS_CALL(f) PS_CMD(0x200F, 0), (void*)(f)
#define PS_LOOP(f) PS_CMD(0x201A, 0), (void*)(f)          /* calls f every frame */
#define PS_YIELD PS_CMD(0x100A, 0)                        /* waits one frame, or for the blocking children */
#define PS_WAIT(ms) PS_CMD(0x1028, ms)
#define PS_UNBLOCK PS_CMD(0x1023, 0)                      /* the parent no longer waits for this process */
#define PS_WAIT_FILES PS_CMD(0x1110, 0)                   /* waits while fn_8023F87C returns zero */
#define PS_FADE(mode, ms) PS_CMD(0x2102, mode), (void*)(ms) /* screen fade; mode 7 also waits one frame */
#define PS_FADE2(mode, ms) PS_CMD(0x2103, mode), (void*)(ms) /* the same without the wait */
#define PS_WAIT_FADE PS_CMD(0x1104, 0)
#define PS_END PS_CMD(0, 0)

/* The message names of a shopkeeper; the screen keeps the table at +0x64 (Msgs in fn_shop.h). The lines of the help bar
   are the same for all six. */
#define SHOP_MESSAGES(who) { \
    "MESS_WISHOP_" who "_CREATE", "MESS_WISHOP_" who "_WELCOME", \
    "MESS_WISHOP_" who "_ASK_OTHER_YES", "MESS_WISHOP_" who "_ASK_OTHER_NO", "MESS_WISHOP_" who "_ASK_OTHER_NO_FACE", \
    "MESS_WISHOP_" who "_ASK_NUM", "MESS_WISHOP_" who "_ASK_NUM_FACE", \
    "MESS_WISHOP_" who "_ASK_CONFIRM", "MESS_WISHOP_" who "_ASK_CONFIRM_RARE", \
    "MESS_WISHOP_" who "_ASK_WHOM", "MESS_WISHOP_" who "_ASK_WHOM_FACE", "MESS_WISHOP_" who "_ASK_WHOM_CONFIRM", \
    "MESS_WISHOP_" who "_TRANS_YUSO_OTHER", \
    "MESS_WISHOP_" who "_NOMONEY_NG", "MESS_WISHOP_" who "_NOMONEY_NG_NEXT", \
    "MESS_WISHOP_" who "_THANKS", \
    "MESS_WISHOP_" who "_ITEMMAX_NG", "MESS_WISHOP_" who "_ITEMMAX_NG_NEXT", \
    "MESS_WISHOP_" who "_ASK_WAREHOUSE", \
    "MESS_WISHOP_" who "_WHMAX_NG", "MESS_WISHOP_" who "_WHMAX_NG_NEXT", \
    "MESS_WISHOP_" who "_CAPACITY_NG", "MESS_WISHOP_" who "_CAPACITY_NG_FACE", "MESS_WISHOP_" who "_CAPACITY_NG_NEXT", \
    "MESS_WISHOP_" who "_EXIT", \
    "MESS_WISHOP_HELP00", "MESS_WISHOP_HELP01", "MESS_WISHOP_HELP02", "MESS_WISHOP_HELP03", "MESS_WISHOP_HELP04", \
    "MESS_WISHOP_HELP05", "MESS_WISHOP_HELP06", 0 }

/* The stock when the caller gives no list. These two tables are not weak only because tools/build/place.py cannot place a
   weak object between unnamed ones, here the strings. */
#define SHOP_WEAPONS { { "IID_IRONSWORD" }, { "IID_IRONLANCE" }, { "IID_IRONAXE" }, { "IID_IRONBOW" }, \
    { "IID_FIRE" }, { "IID_WIND" }, { "IID_THUNDER" }, { "IID_LIGHT" }, { 0 } }
#define SHOP_ITEMS { { "IID_LIVE" }, { "IID_VULNERARY" }, { 0 } }

#pragma push
#pragma readonly_strings on
#pragma pool_strings off /* these strings are objects of their own, not part of the pool of shop_str.h */
/* item shop */
__declspec(weak) void* lbl_8038E938[152] = {
    PS_NAME("BaseWeaponItemShopProc"), PS_LABEL(0x5491), PS_ON_END(fn_8020B250), PS_YIELD, PS_WAIT_FILES,
    PS_ON_IDLE(fn_8020B404),
    PS_GOTO_IF(2, fn_80058718), PS_GOTO_IF(2, fn_8002460C),
    PS_LABEL(1), PS_FADE2(2, 300), PS_GOTO(0),
    PS_LABEL(2), PS_FADE(7, 300), PS_GOTO(0),
    PS_LABEL(0), PS_CALL(fn_80205E50), /* help bar, funds */
    PS_LABEL(3), PS_CALL(fn_80206310), PS_WAIT_FADE, PS_CALL(fn_8020616C), /* item list, greeting */
    PS_LABEL(4), PS_CALL(fn_80206C1C),
    PS_LABEL(5), PS_LOOP(fn_80206E14), /* picks an item */
    PS_LABEL(7), PS_CALL(fn_80207670), /* how many: */
    PS_LABEL(8), PS_CALL(fn_80207C50),
    PS_LABEL(9), PS_LOOP(fn_80207EEC), PS_CALL(fn_80208264), PS_CALL(fn_802082E8), PS_GOTO(6),
    PS_LABEL(10), PS_CALL(fn_80208388), /* only one is sold: */
    PS_LABEL(11), PS_CALL(fn_80208844),
    PS_LABEL(12), PS_LOOP(fn_80208A04), PS_CALL(fn_80208A84), PS_CALL(fn_80208B08), PS_GOTO(6),
    PS_LABEL(6), PS_CALL(fn_80208C00), /* who gets it: */
    PS_LABEL(13), PS_CALL(fn_80208C98),
    PS_LABEL(14), PS_CALL(fn_80209450),
    PS_LABEL(15), PS_LOOP(fn_80209768),
    PS_LABEL(17), PS_CALL(fn_80209C70), PS_CALL(fn_80209DAC), PS_CALL(fn_80209E28), PS_GOTO(16), /* a unit */
    PS_LABEL(18), PS_CALL(fn_8020A314), PS_CALL(fn_8020A448), PS_CALL(fn_8020A4C4), PS_GOTO(16), /* the convoy */
    PS_LABEL(16), PS_WAIT(750), PS_CALL(fn_8020A93C), PS_GOTO(5), /* sold, next one */
    PS_LABEL(24), PS_CALL(fn_8020B03C), PS_WAIT_FADE, PS_CALL(fn_8020B034), PS_GOTO(24), /* back from a unit's screen */
    PS_LABEL(25), PS_CALL(fn_8020B0CC), PS_GOTO(25),
    PS_LABEL(19), PS_LOOP(fn_8020AC0C), PS_GOTO(19), /* messages that wait for a button */
    PS_LABEL(20), PS_LOOP(fn_8020AD10), PS_GOTO(14),
    PS_LABEL(21), PS_LOOP(fn_8020ADD8), PS_GOTO(14),
    PS_LABEL(22), PS_LOOP(fn_8020AE94), PS_GOTO(14),
    PS_LABEL(23), PS_LOOP(fn_8020AF5C), PS_GOTO(27),
    PS_LABEL(26), PS_CALL(fn_8020B170), /* leaves */
    PS_LABEL(27), PS_LOOP(fn_8020B1C8),
    PS_GOTO_IF(28, fn_80058718), PS_GOTO_IF(28, fn_8002460C), PS_FADE(3, 300), PS_WAIT_FADE,
    PS_LABEL(28), PS_GOTO_IFNOT(29, fn_80058718), PS_GOTO_IFNOT(29, fn_8002460C), PS_FADE2(7, 300), PS_UNBLOCK, PS_YIELD,
    PS_LABEL(29), PS_END,
};
extern const Ent lbl_8036FD08[9] = SHOP_WEAPONS;
extern const Ent lbl_8036FD70[3] = SHOP_ITEMS;
/* picked by fn_801E7114 (1..6) */
__declspec(weak) const char* lbl_8038EB98[33] = SHOP_MESSAGES("MUSTON");
__declspec(weak) const char* lbl_8038EC1C[33] = SHOP_MESSAGES("LARABEL");
__declspec(weak) const char* lbl_8038ECA0[33] = SHOP_MESSAGES("JORGE");
__declspec(weak) const char* lbl_8038ED24[33] = SHOP_MESSAGES("DANIEL");
__declspec(weak) const char* lbl_8038EDA8[33] = SHOP_MESSAGES("DAYNE");
__declspec(weak) const char* lbl_8038EE2C[33] = SHOP_MESSAGES("CRIMEA");
/* weapon shop: the same script with its own steps */
__declspec(weak) void* lbl_8038EEB0[152] = {
    PS_NAME("BaseWeaponItemShopProc"), PS_LABEL(0x5491), PS_ON_END(fn_80210808), PS_YIELD, PS_WAIT_FILES,
    PS_ON_IDLE(fn_802109BC),
    PS_GOTO_IF(2, fn_80058718), PS_GOTO_IF(2, fn_8002460C),
    PS_LABEL(1), PS_FADE2(2, 300), PS_GOTO(0),
    PS_LABEL(2), PS_FADE(7, 300), PS_GOTO(0),
    PS_LABEL(0), PS_CALL(fn_8020B408),
    PS_LABEL(3), PS_CALL(fn_8020B8C8), PS_WAIT_FADE, PS_CALL(fn_8020B724),
    PS_LABEL(4), PS_CALL(fn_8020C1D4),
    PS_LABEL(5), PS_LOOP(fn_8020C3CC),
    PS_LABEL(7), PS_CALL(fn_8020CC28),
    PS_LABEL(8), PS_CALL(fn_8020D208),
    PS_LABEL(9), PS_LOOP(fn_8020D4A4), PS_CALL(fn_8020D81C), PS_CALL(fn_8020D8A0), PS_GOTO(6),
    PS_LABEL(10), PS_CALL(fn_8020D940),
    PS_LABEL(11), PS_CALL(fn_8020DDFC),
    PS_LABEL(12), PS_LOOP(fn_8020DFBC), PS_CALL(fn_8020E03C), PS_CALL(fn_8020E0C0), PS_GOTO(6),
    PS_LABEL(6), PS_CALL(fn_8020E1B8),
    PS_LABEL(13), PS_CALL(fn_8020E250),
    PS_LABEL(14), PS_CALL(fn_8020EA08),
    PS_LABEL(15), PS_LOOP(fn_8020ED20),
    PS_LABEL(17), PS_CALL(fn_8020F228), PS_CALL(fn_8020F364), PS_CALL(fn_8020F3E0), PS_GOTO(16),
    PS_LABEL(18), PS_CALL(fn_8020F8CC), PS_CALL(fn_8020FA00), PS_CALL(fn_8020FA7C), PS_GOTO(16),
    PS_LABEL(16), PS_WAIT(750), PS_CALL(fn_8020FEF4), PS_GOTO(5),
    PS_LABEL(24), PS_CALL(fn_802105F4), PS_WAIT_FADE, PS_CALL(fn_802105EC), PS_GOTO(24),
    PS_LABEL(25), PS_CALL(fn_80210684), PS_GOTO(25),
    PS_LABEL(19), PS_LOOP(fn_802101C4), PS_GOTO(19),
    PS_LABEL(20), PS_LOOP(fn_802102C8), PS_GOTO(14),
    PS_LABEL(21), PS_LOOP(fn_80210390), PS_GOTO(14),
    PS_LABEL(22), PS_LOOP(fn_8021044C), PS_GOTO(14),
    PS_LABEL(23), PS_LOOP(fn_80210514), PS_GOTO(27),
    PS_LABEL(26), PS_CALL(fn_80210728),
    PS_LABEL(27), PS_LOOP(fn_80210780),
    PS_GOTO_IF(28, fn_80058718), PS_GOTO_IF(28, fn_8002460C), PS_FADE(3, 300), PS_WAIT_FADE,
    PS_LABEL(28), PS_GOTO_IFNOT(29, fn_80058718), PS_GOTO_IFNOT(29, fn_8002460C), PS_FADE2(7, 300), PS_UNBLOCK, PS_YIELD,
    PS_LABEL(29), PS_END,
};
extern const Ent lbl_80371188[9] = SHOP_WEAPONS;
extern const Ent lbl_803711D0[3] = SHOP_ITEMS;
/* picked by fn_801E70C4 (1..6) */
__declspec(weak) const char* lbl_8038F110[33] = SHOP_MESSAGES("MUSTON");
__declspec(weak) const char* lbl_8038F194[33] = SHOP_MESSAGES("LARABEL");
__declspec(weak) const char* lbl_8038F218[33] = SHOP_MESSAGES("JORGE");
__declspec(weak) const char* lbl_8038F29C[33] = SHOP_MESSAGES("DANIEL");
__declspec(weak) const char* lbl_8038F320[33] = SHOP_MESSAGES("DAYNE");
__declspec(weak) const char* lbl_8038F3A4[33] = SHOP_MESSAGES("CRIMEA");
#pragma pop
#endif
extern char lbl_8038F478[]; /* "Memory allocation failure", defined in fn_802114BC.cpp */
int fn_801E70C4(void);
int fn_801E7114(void);
extern char lbl_803CAB38[];
void* fn_80081194(void*, void*);
void* fn_80081050(void*, void*);
void fn_801E4094(void*);
int fn_801E70C4(void);
void* fn_80076F54(void*);
typedef struct It { u8 pad[0x26]; u8 x26; u8 p27[0x28 - 0x27]; } It;
void fn_80111B34(It*);
void fn_80110BFC(It*, const char*);
void fn_80111B64(void*, const It*);
void fn_80111C24(void*, int);
typedef struct ILN { struct ILN* prev; struct ILN* next; It v; } ILN;
typedef struct IL { int size; ILN* prev; ILN* next; } IL;
typedef struct Pr {
    u8 pad[0x40];
    IL l;
    int x4c, x50, x54, x58;
    u8 x5c, x5d, x5e;
    f32 x60;
    void* x64;
    int x68;
} Pr;
class Gd {
public:
    IL* list;
    ILN* node;
    ~Gd() { if (node != NULL) fn_80079210(node); }
};
static inline void listAdd(IL* l, const It& v, ILN*& e, ILN*& n) {
    e = (ILN*)&l->prev;
    n = (ILN*)fn_80079150(0x30);
    if (n == NULL) {
        fn_80290B48(__files + 0xa0, lbl_8038F478);
        fn_80291BD0();
    }
    {
        Gd g;
        g.list = (IL*)&l->prev;
        g.node = n;
        {
            It* p = &g.node->v;
            if (p != NULL) fn_80111B64(p, &v);
        }
        n = g.node;
        g.node = NULL;
        e->prev->next = n;
        n->prev = e->prev;
        e->prev = n;
        n->next = e;
        l->size++;
    }
}
static inline BOOL bitTest(u32* p, u32 v) {
    for (; v >= 0x20; v -= 0x20, p++) {}
    return (*p & (1 << v)) != 0;
}
static inline void ilClear(IL* l, ILN*& z) { ILN* n;
    n = l->next;
    z = (ILN*)&l->prev;
    if (n != z) {
        ILN* b = z->prev;
        n->prev->next = b->next;
        b->next->prev = n->prev;
        while (n != z) {
            ILN* d;
            fn_80111C24(&n->v, -1);
            d = n;
            n = n->next;
            fn_80079210(d);
            l->size--;
        }
    }
}
static inline void ilInit(IL* l) {
    int z = 0; ILN* e = (ILN*)&l->prev;
    l->size = z;
    l->next = e;
    l->prev = e;
}
#define MK(FN, CLS, KIND, GET, A1, A2, A3, A4, A5, A6, D1, D0) \
Pr* FN(void* parent, void* data) { \
    ILN* ln; \
    ILN* z; \
    ILN* le; \
    Pr* p; \
    Ent* e; \
    if (parent != NULL) { \
        p = (Pr*)fn_80081194(CLS, parent); \
    } else { \
        p = (Pr*)fn_80081050(CLS, parent); \
    } \
    if (p != NULL) { \
        fn_801E4094(p); \
        ilInit(&p->l); \
        p->x4c = 0; \
        p->x50 = 0; \
        p->x54 = 0; \
        p->x58 = 0; \
        p->x5c = 0; \
        p->x5d = 0; \
        p->x5e = 0; \
        p->x60 = 1.0f; \
        p->x64 = 0; \
        p->x68 = 0; \
    } \
    p->x5c = KIND; \
    p->x5d = GET(); \
    switch (p->x5d) { \
    case 1: p->x64 = A1; break; \
    case 2: p->x64 = A2; break; \
    case 3: p->x64 = A3; break; \
    case 4: p->x64 = A4; break; \
    case 5: p->x64 = A5; break; \
    case 6: p->x64 = A6; break; \
    } \
    e = (Ent*)fn_80076F54(data); \
    if (data == NULL || e == NULL || e->name == NULL) { \
        e = (Ent*)D1; \
        if (p->x5c == 0) e = (Ent*)D0; \
    } \
    ilClear(&p->l, z); \
    { \
        It t; \
        fn_80111B34(&t); \
        for (; e->name != NULL; e++) { \
            fn_80110BFC(&t, e->name); \
            if (e->x4 != 0) { \
                if (bitTest((u32*)(lbl_803CAB38 + 0x104), e->x5)) continue; \
                t.x26 = e->x5; \
            } \
            listAdd(&p->l, t, le, ln); \
        } \
        fn_80111C24(&t, -1); \
    } \
    return p; \
}
MK(fn_80205778, lbl_8038EEB0, 0, fn_801E70C4, lbl_8038F110, lbl_8038F194, lbl_8038F218, lbl_8038F29C, lbl_8038F320, lbl_8038F3A4, lbl_803711D0, lbl_80371188)
MK(fn_80205AE4, lbl_8038E938, 1, fn_801E7114, lbl_8038EB98, lbl_8038EC1C, lbl_8038ECA0, lbl_8038ED24, lbl_8038EDA8, lbl_8038EE2C, lbl_8036FD70, lbl_8036FD08)
}
