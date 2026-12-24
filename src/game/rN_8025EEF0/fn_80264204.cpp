/* fn_80264204: exact. The table search re-reads the count through lbl_804306E8 in the loop condition and
 * in the final test: a named `n` (or an inline helper returning the index) moves the volatile registers. */
/* Dictionary menu: move the list cursor and remember the selected entry */
#include "game/rN_8025EEF0/dict.h"

#pragma use_lmw_stmw on

extern "C" {

void fn_80264204(int page, int cur, int instant) {
    u8* save;
    DictState* pg;
    int ofs;
    pg = DICT_PAGE(lbl_804CC004, page);
    save = fn_8024BC94();
    ofs = cur - (int)pg->f40;
    if (ofs < 0) {
        ofs = 0;
    }
    if (ofs >= 9) {
        ofs = 8;
    }
    if (lbl_804CC004->listCount != 0) {
        int y = ofs * 0x1C + 0x84;
        if (instant) {
            pg->m2E = 0x24;
            pg->m30 = y;
            pg->m32 = 0x24;
            pg->m34 = y;
            pg->m36 = 0;
        } else {
            pg->m2E = pg->m2A;
            pg->m30 = pg->m2C;
            pg->m32 = 0x24;
            pg->m34 = y;
            pg->m36 = 4;
        }
        pg->cur = cur;
        switch (page) {
        case 0: {
            int i;
            void* sel = lbl_804CC004->list[pg->cur];
            for (i = 0; i < *lbl_804306E8.cnt1; i++) {
                if (sel == &lbl_804306E8.t1[i]) {
                    break;
                }
            }
            if (i != *lbl_804306E8.cnt1) {
                *(s16*)(save + 0x18EA) = i;
            }
            break;
        }
        case 1: {
            int i;
            void* sel = lbl_804CC004->list[pg->cur];
            for (i = 0; i < *lbl_804306E8.cnt4; i++) {
                if (sel == &lbl_804306E8.t4[i]) {
                    break;
                }
            }
            if (i != *lbl_804306E8.cnt4) {
                *(s16*)(save + 0x18EC) = i;
            }
            break;
        }
        }
    }
}

}
