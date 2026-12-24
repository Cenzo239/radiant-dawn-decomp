/* EXACT (round m9, m9-s): fn_801B0E88. Picture list: move the help cursor. Computes the cursor target (x, y)
 * for the current area (+0x28: 0 tabs, 1 and 2 the two thumbnail columns), starts a 4-frame move from the old
 * position, stores the scroll value v and, when the help display is on (fn_801A2224), shows the help text for
 * the area/tab at (x, y) via fn_801A1DCC. From equiv/fn_801B0E88.cpp; the fix is `x = d->x1C; x += 0x10;` in
 * case 0 only (in-place add keeps x in r31 and d in r5). Port caveat: as in the original, x and y (and s in
 * the help switch) are left unset when the area or tab index is out of range. */
#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/u_801B00C0.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036DCE0) */
extern "C" {
/* Scaffolding, not game code: the pool offsets of the strings of fn_801B05F8, which come first. */
#pragma push
#pragma force_active off
void StringPool_801B0E88(const char** p) {
    p[0] = "TUT_CHAPTER";
    p[1] = "TUT_CATEGORY";
    p[2] = "TUT_INITIAL";
    p[3] = "TUT_DATA";
}
#pragma pop

extern u8 lbl_8041EB20[];
int fn_801A2224(void* p);
const char* fn_800D0864(const char* s);
void fn_801A1DCC(void* p, const char* s, f32 x, f32 y);
void fn_801B0E88(int v) {
    int x;
    int y;
    const char* s;
    TutMenu* d = lbl_804CB9BC;
    switch (d->x28) {
    case 0:
        x = d->x1C;
        x += 0x10;
        y = d->x20 + 0xA + d->x24 * 0x1C;
        break;
    case 1:
        x = d->x1C + 0x78;
        y = d->x20 + 0x22 + (d->x2C - d->x38 / 32) * 32;
        break;
    case 2:
        x = d->x1C + 0xF5;
        y = d->x20 + 0x22 + (d->x2C - d->x38 / 32) * 32;
        break;
    }
    lbl_804CB9BC->x54 = lbl_804CB9BC->x4C;
    lbl_804CB9BC->x58 = lbl_804CB9BC->x50;
    lbl_804CB9BC->x5C = x;
    lbl_804CB9BC->x60 = y;
    lbl_804CB9BC->x48 = 4;
    lbl_804CB9BC->x44 = lbl_804CB9BC->x38;
    lbl_804CB9BC->x34 = v;
    lbl_804CB9BC->x30 = v;
    if (fn_801A2224(lbl_8041EB20) != 0) {
        switch (lbl_804CB9BC->x28) {
        case 0:
            switch (lbl_804CB9BC->x24) {
            case 0:
                s = "MH_TUT_CHAPTER_TAB";
                break;
            case 1:
                s = "MH_TUT_CATEGORY_TAB";
                break;
            case 2:
                s = "MH_TUT_INITIAL_TAB";
                break;
            }
            break;
        case 1:
            s = "MH_TUT_TAG";
            break;
        case 2:
            s = "MH_TUT_ITEM";
            break;
        }
        fn_801A1DCC(lbl_8041EB20, fn_800D0864(s), x, y);
    }
}
}
