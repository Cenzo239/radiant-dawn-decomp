/* fn_80263B64: dictionary menu, release the portrait resources.
   Both loops index their tables (the 0x18/0x10 steps are strength-reduction temps, coloured before the locals);
   the entry pointer is a named local in byte-offset form, assigned inside the test
   (`if ((e = (Dict10*)((u8*)t3 + i2 * 0x10))->name != 0)`) and declared last so it is coloured after name and i. */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/calls.h"

#pragma use_lmw_stmw on

extern "C" {

void* fn_800D4228(const char* s);
void fn_80039030(void);

void fn_80263B64(void) {
    char buf[0x40];
    const char* name;
    int i2;
    int i;
    Dict10* e;

    if (lbl_804CC004->m7C != 0) {
        fn_80081A90(lbl_804CC004->m7C);
    }
    lbl_804CC004->m7C = 0;
    i = 0;
    for (; i < *lbl_804306E8.cnt2; i++) {
        const char* s = lbl_804306E8.t2[i].name;
        if (s != 0) {
            fn_80290DDC(buf, lbl_80372C90 + 0x11C, s);
            void* p = fn_800D4228(buf);
            if (p != 0) {
                fn_80081A90(p);
            }
        }
    }
    i2 = 0;
    for (; i2 < *lbl_804306E8.cnt3; i2++) {
        if ((e = (Dict10*)((u8*)lbl_804306E8.t3 + i2 * 0x10))->name != 0) {
            if (*(u32*)(fn_8024BC94() + 0x18C0) & 0x80000000) {
                name = e->name;
                if (fn_80291188(name, lbl_80372C90 + 0x1F7) == 0 || fn_80291188(name, lbl_80372C90 + 0x200) == 0) {
                    fn_80290DDC(buf, lbl_80372C90 + 0x20B, name);
                } else {
                    fn_80290DDC(buf, lbl_80372C90 + 0x11C, name);
                }
            } else {
                fn_80290DDC(buf, lbl_80372C90 + 0x11C, e->name);
            }
            void* p = fn_800D4228(buf);
            if (p != 0) {
                fn_80081A90(p);
            }
            fn_80290DDC(buf, lbl_80372C90 + 0x11C, e->b);
            p = fn_800D4228(buf);
            if (p != 0) {
                fn_80081A90(p);
            }
        }
    }
    fn_80039030();
}

}
