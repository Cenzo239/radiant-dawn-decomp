#include "game/rE_800E5DE4/onbtwin.h"
/* "E_OnBtVary" process: runs a unit's displayed HP from one value to another. */
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80367458) */

extern void fn_80253EE4(char*, f32);

/* Only the per-function check needs this helper: it puts the strings of the functions before into the pool. */
void pool_800EFDB0(const char** s) {
    s[0] = "window/onbtlwin.cms"; /* 0x0 */
    s[1] = "MT_\x94\xE0";         /* 0x14 */
    s[2] = "MT_\x95\xC7";         /* 0x1A */
    s[3] = "MT_\x93y\x94X";       /* 0x20 */
}

/* Per frame: moves the HP towards the target, with a sound on every other frame while it rises. */
void fn_800EFDB0(OnBtVary* p) {
    p->t++;
    p->h->unk6 = fn_8001EF30(p->from, p->to, (f32)p->n, (f32)p->t);
    fn_800D5AF0(p->h);
    if (p->to > p->from && (p->t & 1)) {
        fn_80253EE4("SFX_SYS_HP_RECOVER1", 0.0f);
    }
    if (p->t >= p->n) {
        fn_80083B78(p);
    }
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off /* the name stands by itself before the pool */
void* lbl_80384F18[9] = {
    (void*)0x2003, (void*)"E_OnBtVary",
    (void*)0x2004, (void*)fn_800EFD74,
    (void*)0x100A,
    (void*)0x201A, (void*)fn_800EFDB0,
    (void*)0x631001, /* label 99: nothing to do (fn_800EFEB8) */
    0,
};
#pragma pop
#endif

/* Starts the HP change of a unit by diff (any one still running for it is ended first). */
void fn_800EFEB8(Handle* h, int diff, void* parent) {
    OnBtVary* p;
    if (h) {
        fn_800893E4(lbl_80384F18, (int (*)(OnBtIcon*, s32*))fn_800EFE88, (s32*)h);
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
