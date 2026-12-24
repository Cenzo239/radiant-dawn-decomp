/* THP read thread: its main loop. The queues and the thread are in thp_read_bss.h. */
#include "game/rI_801DD7D4/fn_thp.h"
#include "game/rI_801DD7D4/thp_read_bss.h"
#pragma auto_inline off
extern "C" {
int fn_802F6C90(void*, void*, int, int, int);
#if TARGET_PC
FE10_PROTO void fn_80236A48(p32arg);
#else
void fn_80236A48(int);
#endif
#define T lbl_80420420
#pragma push
#pragma use_lmw_stmw on
/* PopFreeReadBuffer */
static inline int* popFree(void) { int* m; fn_8031D34C(sFree, &m, 1); return m; }
/* Reader */
void fn_80237B78(void) {
    int off; int n; int i; i = 0;
    off = T.b8;
    n = T.bc;
    for (;;) {
        int* msg = popFree();
        int r;
        r = fn_802F6C90(&T, (void*)msg[0], n, off, 2);
        if (r != n) {
            if (r == -1) T.a8 = -1;
            if (i == 0) fn_80236A48(0);
            fn_80320548(sThread);
        }
        msg[1] = i;
        fn_8031D284(sRead, msg, 1);
        off += n;
        n = *(int*)msg[0];
        u32 k = (i + T.c0) % T.a50;
        if (k == T.a50 - 1) {
            if (T.a6 & 1) off = T.a64;
            else fn_80320548(sThread);
        }
        i++;
    }
}
#pragma pop
}
