/* fn_8021F5C4: builds the title bar (0x50 widget, id 0x80, kept in the screen at 0x54) and the help bar of the bonus
   experience screen, enables the help bar's second line in the special modes and sets the help text.
   Exact (check_func.py --symbol-map fn_8021F5C4.symbols.json --strict-references): help bar via game/helpbar.h. */
#include "game/helpbar.h"
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/assign_exp_str.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_8038CA50[], lbl_8038CA18[];
int fn_80058718(void);
int fn_8002460C(void);
void* fn_801E5640(void*, int, int);
}
struct WA { WF w; const char* a40; s16 a44; u8 a46; };
struct Sc { u8 p[0x54]; WA* a54; };
extern "C" {
void fn_8021F5C4(Sc* s);
#if !TARGET_PC /* the port takes the data objects from the dtk split */
void fn_801E58A0(void), fn_8021F8C8(void), fn_8021FA30(void), fn_8021FF40(void), fn_80220198(void), fn_8022052C(void);
void fn_80220A1C(void), fn_80220B78(void), fn_80220DA0(void), fn_80220DA4(void), fn_80220E5C(void), fn_80220F28(void);
void fn_80220FD4(void), fn_80221050(void), fn_8022130C(void), fn_80221DBC(void), fn_80221E3C(void);

/* Process script of the screen, started by fn_80221EBC and fn_80221F44. A command word holds the opcode in bits 0-11, the
 * length in words in bits 12-15 and an argument in the upper half (format: rJ_800799AC/NOTES.md). Used here:
 *   0x2003 name                      0x100A sleep
 *   0x2004 callback at the end       0x100C go to a label
 *   0x2005 callback of every frame   0x200F call
 *   0x1001 label                     0x201A call every frame until fn_80083B78 stops it
 *   0x2010 go to a label if the call returns nonzero, 0x2011 if it returns zero
 *   0x2102, 0x2103 screen fade (operand: its time), 0x1104 wait for it, 0x1023 the parent goes on
 * The steps go to other labels with fn_80083DC4. */
#pragma push
#pragma pool_strings off
void* lbl_8038FC40[97] = {
    (void*)0x2003, (void*)"BaseAssignExpProc",
    (void*)0x54911001,
    (void*)0x2004, (void*)fn_8021F8C8,
    (void*)0x100A,
    (void*)0x2005, (void*)fn_801E58A0,
    (void*)0x22010, (void*)fn_80058718,
    (void*)0x22010, (void*)fn_8002460C,
    (void*)0x11001,
    (void*)0x22103, (void*)300,
    (void*)0x100C,
    (void*)0x21001,
    (void*)0x72102, (void*)300,
    (void*)0x100C,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_8021F5C4, /* caption and help bar */
    (void*)0x31001,
    (void*)0x200F, (void*)fn_8021FA30, /* builds the list of units and the panels of the chosen one */
    (void*)0x41001, /* choose a unit */
    (void*)0x200F, (void*)fn_8021FF40,
    (void*)0x51001,
    (void*)0x201A, (void*)fn_80220198,
    (void*)0x61001, /* builds the panel that asks for the experience */
    (void*)0x200F, (void*)fn_8022052C,
    (void*)0x71001, /* choose the experience */
    (void*)0x200F, (void*)fn_80220A1C,
    (void*)0x81001,
    (void*)0x201A, (void*)fn_80220B78,
    (void*)0x91001,
    (void*)0x200F, (void*)fn_80220DA0,
    (void*)0xA1001, /* question */
    (void*)0x200F, (void*)fn_80220DA4,
    (void*)0x200F, (void*)fn_80220E5C,
    (void*)0xB1001, /* gives it, then the level up if there is one */
    (void*)0x200F, (void*)fn_80220F28,
    (void*)0x200F, (void*)fn_80220FD4,
    (void*)0xC1001, /* once more while experience is left, otherwise back to the choice of the unit */
    (void*)0x200F, (void*)fn_80221050,
    (void*)0x7100C,
    (void*)0xD1001, /* fn_80221F44 starts here: the screen as it was before the level up */
    (void*)0x2005, (void*)fn_801E58A0,
    (void*)0x22103, (void*)300,
    (void*)0x200F, (void*)fn_8021F5C4,
    (void*)0x200F, (void*)fn_8022130C,
    (void*)0xC100C,
    (void*)0xE1001, /* back from the unit's info page (fn_801E6C44): selects the unit it showed last */
    (void*)0x200F, (void*)fn_80221DBC,
    (void*)0x1104,
    (void*)0xE100C,
    (void*)0xF1001, /* back from the list of units (fn_801E6D50) */
    (void*)0x200F, (void*)fn_80221E3C,
    (void*)0xF100C,
    (void*)0x101001, /* leave */
    (void*)0x1104,
    (void*)0x112010, (void*)fn_80058718,
    (void*)0x112010, (void*)fn_8002460C,
    (void*)0x32103, (void*)300,
    (void*)0x1104,
    (void*)0x111001,
    (void*)0x122011, (void*)fn_80058718,
    (void*)0x122011, (void*)fn_8002460C,
    (void*)0x72103, (void*)300,
    (void*)0x1023,
    (void*)0x100A,
    (void*)0x121001,
    0,
};
#pragma pop
#endif
}
static inline WA* newA(void) {
    WA* a = (WA*)fn_80079150(0x50);
    if (a != NULL) {
        wfInit(&a->w, 0x10, 0x13, 0x250, 0x3b, 0x240, 0x28, 0x1c2, 0x10);
        a->w.vt = lbl_8038CA50;
        a->a40 = 0;
        a->a44 = 0x20;
        a->a46 = 0;
        ((VO0N*)a)->v2C();
        a->w.vt = lbl_8038CA18;
        ((VO0N*)a)->v2C();
    }
    return a;
}
static inline void setHelp(void* s, const char* const& t) {
    HbHelpBar* h = (HbHelpBar*)fn_801E5640(s, -0x1000, 0);
    if (h != NULL) h->a64 = t;
}
extern "C" {
void fn_8021F5C4(Sc* s) {
    {
        WA* r = newA();
        s->a54 = r;
        if (r != NULL) r->w.rc++;
    }
    s->a54->w.id = 0x80;
    s->a54->w.a28 = 8;
    s->a54->a40 = "MESS_EDU_EXP_SELECTUNIT";
    fn_801E5448(s, s->a54);
    {
        HbHelpBar* b = new HbHelpBar;
        int one = 1;
        b->id = -0x1000;
        b->s.w[3] = one;
        b->a64 = "";
        b->flags |= 0x10;
        b->a60 = 0;
        b->a28 = 8;
        fn_801E5448(s, b);
        if (fn_80058718() != 0 && fn_8002460C() != 0) {
            HbHelpBar* h = (HbHelpBar*)fn_801E5640(s, -0x1000, 0);
            if (h != NULL) h->a60 = one;
        }
    }
    setHelp(s, "MESS_EDU_EXP_HELP00");
}
}
