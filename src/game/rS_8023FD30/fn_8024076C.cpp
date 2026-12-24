#include "game/rS_8023FD30/types.h"
#include "game/rS_8023FD30/talk_list.h"
/* Scrolling list window helpers. */
struct ListWin {
    u8 pad00[0xA];
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 v12;
    s16 v14;
    s16 v16;
    s16 v18;
    u8 pad1A[4];
    s16 v1E;
    s16 v20;
    u8 pad22[0x56 - 0x22];
    s16 cursor;
    u8 pad58[4];
    s16 top;
    u8 pad5E[0x6C - 0x5E];
    u32 count;
};
extern "C" {
/* Puts the cursor on row i and scrolls so that it is one of the seven rows in view. */
void fn_8024076C(ListWin* w, u32 i) {
    u32 n = w->count;
    if (i > n - 1) {
        i = (s16)(n - 1);
    }
    if ((int)i < 0) {
        i = 0;
    }
    if (n <= 7) {
        w->cursor = i;
        w->top = 0;
        return;
    }
    int top = w->top;
    if (n - top < 7) {
        w->cursor = i;
        w->top = n - 7;
        return;
    }
    if (top < (int)i && (int)(i - top) < 6) {
        w->cursor = i;
        return;
    }
    if (i == 0) {
        w->top = i;
        w->cursor = i;
        return;
    }
    w->cursor = i;
    w->top = i - 1;
}
/* Id of the text for the help window */
const char* fn_80240804(void) {
    return "MH_INFO_SELUNIT";
}
}
