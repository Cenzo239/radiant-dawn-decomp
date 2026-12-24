/* fn_80213B4C: builds the title box (0x50 widget, id 0x80) and the help bar (0x68 widget, id -0x1000) of the
   support screen, enables the help bar's second line in the special modes and sets its text.
   Exact (check_func.py --symbol-map fn_80213B4C.symbols.json --strict-references). */
#include "game/helpbar.h"
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/support_str.h"
#pragma auto_inline off
extern "C" {
extern u8 lbl_8038CA50[], lbl_8038CA18[];
void* fn_801E5640(void*, int, int);
int fn_80058718(void);
int fn_8002460C(void);
void fn_80213B4C(void* s);
#if !TARGET_PC /* the port takes the data objects from the dtk split */
void fn_801E58A0(void), fn_80213E24(void), fn_80213F8C(void), fn_80214704(void), fn_8021491C(void), fn_80214C00(void);
void fn_80215024(void), fn_80215148(void), fn_80215490(void), fn_80215688(void), fn_80215828(void), fn_80215984(void);
void fn_80215B44(void), fn_80215D04(void), fn_802160C0(void), fn_802161FC(void), fn_80216478(void), fn_802165B4(void);
void fn_8021667C(void);

/* Process script of the support screen, started by fn_80216744. A command word holds the opcode in bits 0-11, the length
 * in words in bits 12-15 and an argument in the upper half (format: rJ_800799AC/NOTES.md). Used here:
 *   0x2003 name                      0x100A sleep
 *   0x2004 callback at the end       0x100C go to a label
 *   0x2005 callback of every frame   0x200F call
 *   0x1001 label                     0x201A call every frame until fn_80083B78 stops it
 *   0x2010 go to a label if the call returns nonzero, 0x2011 if it returns zero
 *   0x2102, 0x2103 screen fade (operand: its time), 0x1104 wait for it, 0x1023 the parent goes on
 * The steps go to other labels with fn_80083DC4. */
#pragma push
#pragma pool_strings off
void* lbl_8038F5C8[94] = {
    (void*)0x2003, (void*)"BaseSupportProc",
    (void*)0x2004, (void*)fn_80213E24,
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
    (void*)0x200F, (void*)fn_80213B4C, /* caption and help bar */
    (void*)0x41001,
    (void*)0x200F, (void*)fn_80213F8C, /* builds the list of units and the panels next to it */
    (void*)0x51001, /* choose a unit */
    (void*)0x200F, (void*)fn_80214704,
    (void*)0x61001,
    (void*)0x201A, (void*)fn_8021491C,
    (void*)0x71001, /* its panel and the list of possible partners */
    (void*)0x200F, (void*)fn_80214C00,
    (void*)0x81001, /* choose the partner */
    (void*)0x200F, (void*)fn_80215024,
    (void*)0x91001,
    (void*)0x201A, (void*)fn_80215148,
    (void*)0xA1001, /* the partner's panel */
    (void*)0x200F, (void*)fn_80215490,
    (void*)0xB1001, /* question: support, or raise or end the one they have */
    (void*)0x200F, (void*)fn_80215688,
    (void*)0x200F, (void*)fn_80215828,
    (void*)0xC1001, /* second question, when a support has to end */
    (void*)0x200F, (void*)fn_80215984,
    (void*)0x200F, (void*)fn_80215B44,
    (void*)0xD1001, /* starts or raises the support */
    (void*)0x200F, (void*)fn_80215D04,
    (void*)0x201A, (void*)fn_802160C0,
    (void*)0x8100C,
    (void*)0xE1001, /* ends it */
    (void*)0x200F, (void*)fn_802161FC,
    (void*)0x201A, (void*)fn_80216478,
    (void*)0x8100C,
    (void*)0xF1001, /* back from the unit's info page (fn_801E6C44): selects the unit it showed last */
    (void*)0x200F, (void*)fn_802165B4,
    (void*)0x1104,
    (void*)0xF100C,
    (void*)0x101001, /* back from the list of units (fn_801E6D50) */
    (void*)0x200F, (void*)fn_8021667C,
    (void*)0x10100C,
    (void*)0x111001, /* leave */
    (void*)0x1104,
    (void*)0x122010, (void*)fn_80058718,
    (void*)0x122010, (void*)fn_8002460C,
    (void*)0x32103, (void*)300,
    (void*)0x1104,
    (void*)0x121001,
    (void*)0x132011, (void*)fn_80058718,
    (void*)0x132011, (void*)fn_8002460C,
    (void*)0x72103, (void*)300,
    (void*)0x1023,
    (void*)0x100A,
    (void*)0x131001,
    0,
};
#pragma pop
#endif
}
struct WA { WF w; const char* a40; s16 a44; u8 a46; };
static inline void setHelp(void* s, const char* const& str) {
    HbHelpBar* h = (HbHelpBar*)fn_801E5640(s, -0x1000, 0);
    if (h != NULL) h->a64 = str;
}
extern "C" void fn_80213B4C(void* s) {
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
    a->w.id = 0x80;
    a->a40 = "MESS_SUPPORT_ASK_SELUNIT";
    fn_801E5448(s, a);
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
    setHelp(s, "MESS_SUPPORT_HELP00");
}
