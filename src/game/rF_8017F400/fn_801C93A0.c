/* fn_801C93A0: exact. A decompdecomp agent's draft with #pragma use_lmw_stmw on, found by a pragma sweep. */
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void fn_80126EB0(void *, s8, s8);
void fn_80114D00(void *);
void fn_8012152C(void *, s8 *, s8 *);
void fn_800E8C54(int, int, void *);
/* declared as in the C files of the same unit (fn_801C94C8.c, fn_801C971C.c) */
#if TARGET_PC
FE10_PROTO void fn_80026C44(void *, void *, void *);
FE10_PROTO void fn_8002C0EC(void *, char);
FE10_PROTO void fn_8006C794(void *);
#else
M2C_UNK fn_80026C44();
M2C_UNK fn_8002C0EC();
M2C_UNK fn_8006C794();
#endif
extern u8 lbl_803C8E80[0x1648];
extern u8 lbl_803CA870[0x130];
extern u8 lbl_803EC898[0x15867];

int fn_801C93A0(void *arg) {
    u8 *a = lbl_803CA870;
    u8 *unit = *(u8 **)a;
    void *other = *(void **)(a + 4);
    s8 x = unit[0x102], y = unit[0x103];
    lbl_803EC898[0xd + x + y * 64] = 0xff;
    fn_8012152C(other, &x, &y);
    fn_80126EB0(other, x, y);
    fn_80114D00(lbl_803EC898);
    fn_80026C44(lbl_803C8E80, *(void **)a, *(void **)(a + 4));
    fn_8002C0EC(lbl_803C8E80, (s8)a[0xe]);
    fn_8006C794(lbl_803C8E80);
    fn_800E8C54(x, y, arg);
    return 1;
}
