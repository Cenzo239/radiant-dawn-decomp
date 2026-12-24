/* Support list: add an unordered pair (a, b) with its level unless present (at most 0x60). */
#include "game/rH_80112B48/types.h"
#include "game/rH_80112B48/u_8011936C.h"
extern "C" {
void fn_80119BB4(void* a, void* b, u8 c) {
    /*P*/
    int i;
    SupEnt* e;
    void* t;
    int n;
    int r;
/*E*/
    n = lbl_804CB80C;
    e = lbl_80412C18;
    for (i = 0, r = 0; i < n; i++, e++) {
        t = e->a;
        if ((a == t && b == e->b) || (a == e->b && b == t)) {
            r = 1;
            break;
        }
    }
    if (!r && n < 0x60) {
        e = &lbl_80412C18[n];
        e->a = a;
        e->b = b;
        e->c = c;
        lbl_804CB80C++;
    }
}
}
