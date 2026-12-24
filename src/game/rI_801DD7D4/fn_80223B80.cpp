/* fn_80223B80: one row of the skill list: the skill (fn_801080CC draws its icon, its name and the capacity it takes) and
   the line under it. Class, field and local names are guesses. */
#include "game/rI_801DD7D4/types.h"
extern "C" {
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E720(f32);
struct It { u8 p[0x20]; u8 x20; };
struct D8 { void* p; u8 k; bool f; };
#if TARGET_PC
FE10_PROTO void fn_801080CC(D8*, ptr32<const void>, int, int, void*);
#else
void fn_801080CC(D8*, void*, int, int, void*);
#endif
void fn_801D8ADC(int, s16, s16, int);
struct T4 { u8 p[0x12]; s16 x12, x14, x16, x18; u8 p1[4]; s16 x1e; u8 p2[0x2e]; void* x50; u8 p3[0xc]; u8 x60_[2]; s16 x62; };
void fn_80223B80(T4* o, int a, int b, int c, It* t, void* e) {
    D8 d;
    d.p = t;
    d.k = 2;
    d.f = false;
    if (t) d.f = t->x20 == 0;
    fn_801080CC(&d, e, a, b, o->x50);
    fn_8007E154();
    fn_8007E720(0.5f);
    fn_8007E164();
    fn_801D8ADC(a, b + o->x62 - 0xc, (s16)(o->x16 - o->x12) - o->x1e * 2, 0x10);
    fn_8007E154();
    fn_8007E720(-0.5f);
    fn_8007E164();
}
}
