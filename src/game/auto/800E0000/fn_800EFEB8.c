#include "game/rE_800E5DE4/evproc.h"

/* "E_OnBtVary" process: runs a unit's displayed HP from one value to another. */
typedef struct VaryProc {
    u8 pad0[0x30];
    Handle* h;  /* 0x30 */
    s32 t;      /* 0x34: frames done */
    s32 n;      /* 0x38: frames in all */
    u8 pad3C[4];
    f32 from;   /* 0x40 */
    f32 to;     /* 0x44 */
} VaryProc;

extern void fn_80253EE4(char*, f32);

/* Per frame: moves the HP towards the target, with a sound on every other frame while it rises. */
void fn_800EFDB0(VaryProc* p) {
    p->t++;
    p->h->unk6 = fn_8001EF30(p->from, p->to, (f32)p->n, (f32)p->t);
    fn_800D5AF0(p->h);
    if (p->to > p->from && (p->t & 1)) {
        fn_80253EE4((char*)lbl_80367458 + 0x28, 0.0f); /* "SFX_SYS_HP_RECOVER1" */
    }
    if (p->t >= p->n) {
        fn_80083B78(p);
    }
}

/* Starts the HP change of a unit by diff (any one still running for it is ended first). */
void fn_800EFEB8(Handle* h, int diff, void* parent) {
    VaryProc* p;
    if (h) {
        fn_800893E4(lbl_80384F18, (int (*)(MsgProc*, s32*))fn_800EFE88, (s32*)h);
        p = fn_80081050(lbl_80384F18, parent);
        p->h = h;
        p->from = h->unk6;
        p->to = diff + p->h->unk6;
        p->t = 0;
        p->n = diff;
        if (diff > 0) {
            p->n *= 4;
        }
        if (p->n > 50) {
            p->n /= 2;
        }
        if (p->n == 0) {
            fn_80083DC4(p, 99);
        }
        if (p->n < 0) {
            p->n -= p->n * 2;
        }
    }
}
