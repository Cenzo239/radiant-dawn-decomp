#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/u_801B00C0.h"
#pragma auto_inline off
extern "C" {
extern void fn_80079210(void*);
extern void fn_800761F0(void*);
extern void fn_80006A2C(void*);

/* end of the menu's process: frees the files, the tutorial list and the scroll bar */
void fn_801B0850(void) {
    TutList* l;
    TutNode* b;
    TutNode* a;
    fn_800761F0(lbl_804CB9BC->data);
    fn_80006A2C(lbl_804CB9BC);
    l = lbl_804CB9BC->list;
    if (l) {
        if (l) {
            if (l) {
                a = l->first;
                b = (TutNode*)&l->last;
                if (a != b) {
                    { TutNode* z = b->prev;
                    a->prev->next = z->next;
                    z->next->prev = a->prev; }
                    while (a != b) {
                        TutNode* t = a;
                        a = a->next;
                        fn_80079210(t);
                        l->size--;
                    }
                }
            }
        }
        fn_80079210(l);
    }
    if (lbl_804CB9BC->bar) lbl_804CB9BC->bar->destroy(1);
}
}
