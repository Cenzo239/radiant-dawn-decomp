/* fn_80054378: exact. Matched with decompdecomp agents. */
#include "game/rC2_8005259C/u_80053E7C.h"
extern unsigned char lbl_803E7320[4616];
void *fn_80081194(void *, void *);
extern unsigned char *lbl_804CB810;
void fn_800CFB34(void *);
void fn_8010E41C(void *, int);
void fn_8005449C(void *);
void fn_8005474C(void);
typedef struct { signed char a, b; unsigned char c, pad; int d, e, f, g; unsigned char rest[16]; } FE10ListEntry;
void *fn_800CFBFC(void *);
int fn_80089C88(int);
#pragma use_lmw_stmw on

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern unsigned char lbl_8037DD88[152];
#else
void fn_800549F0(void *);
void fn_80054B28(void);
#pragma push
#pragma pool_strings off /* the name is an object of its own, not part of the string pool */
#pragma readonly_strings on
/* E_RoundHP: changes of the HP at the start of a turn (list made by fn_80054378) */
void *lbl_8037DD88[38] = {
    (void *)0x2003, (void *)"E_RoundHP",
    (void *)0x100A,
    (void *)0x1001, /* 0: one unit */
    (void *)0x200F, (void *)fn_80053E7C,
    (void *)0x1206,
    (void *)0x200F, (void *)fn_800549F0, /* the effect of the entry's kind */
    (void *)0x100A,
    (void *)0x200F, (void *)fn_80054B28,
    (void *)0x2012, (void *)fn_80053DBC,
    (void *)0x200F, (void *)fn_80054B7C,
    (void *)0x200F, (void *)fn_80113370,
    (void *)0x2025, (void *)"E_TaikiToken",
    (void *)0x2012, (void *)fn_8009FB28,
    (void *)0x2012, (void *)fn_8009F1A8,
    (void *)0x2012, (void *)fn_8009EEEC,
    (void *)0x2012, (void *)fn_800A1D40,
    (void *)0x200F, (void *)fn_80053A7C,
    (void *)0x100A,
    (void *)0x200F, (void *)fn_80053F34,
    (void *)0x100C,
    (void *)0x631001,
    (void *)0x200F, (void *)fn_80113370,
    0,
};
#pragma pop
#endif

int fn_80054378(void *a) {
    int i;
    unsigned char local[16];
    signed char r;
    FE10ListEntry *e;
    unsigned char *p;
    fn_800CFB34(lbl_803E7320);
    fn_8010E41C(local, 0);
    for (i = 1; i <= 0xfe; i++) {
        int n = (unsigned char)i;
        if (n) p = lbl_804CB810 + (n - 1) * 0x3f0;
        else p = 0;
        if (*(void **)(p + 0xec) && local[(*(unsigned char **)(p + 0xf4))[8]] && !(*(unsigned int *)(p + 0x10c) & 4)) {
            fn_8005449C(p);
            if (((*(unsigned short *)(p + 0x110) >> 13) & 7) != 0) {
                unsigned char z, y, x;
                r = fn_80089C88(3) + 1;
                e = (FE10ListEntry *)fn_800CFBFC(lbl_803E7320);
                z = p[0xfc];
                y = p[0x103];
                x = p[0x102];
                e->a = x;
                e->b = y;
                e->c = z;
                e->d = 3;
                e->e = -r;
            }
        }
    }
    fn_8005474C();
    if (*(int *)lbl_803E7320 == 0) return 0;
    fn_80081194(lbl_8037DD88, a);
    return 1;
}
