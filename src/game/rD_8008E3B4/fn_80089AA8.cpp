/* Random numbers: the generator of the game (a shift register of 48 bits) and a second, simple one: 0x80089AA8..0x80089EF0.
 * fn_80089BDC and fn_80089BFC load and store the state of the first one. */
#include "game/rD_8008E3B4/types.h"

extern "C" {

typedef struct Rng {
    u16 a;
    u16 b;
    u16 c;
} Rng;
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Rng lbl_804CB5D0;
extern u32 lbl_804CB5D8;
#else
Rng lbl_804CB5D0; /* state of the generator */
u32 lbl_804CB5D8; /* state of the second one (fn_80089ED0) */
#endif

static inline u16 rnd(void)
{
    u16 t = (lbl_804CB5D0.b << 11) + (lbl_804CB5D0.a >> 5);
    lbl_804CB5D0.c = lbl_804CB5D0.c << 1;
    if (lbl_804CB5D0.b & 0x8000) {
        lbl_804CB5D0.c++;
    }
    t ^= lbl_804CB5D0.c;
    lbl_804CB5D0.c = lbl_804CB5D0.b;
    lbl_804CB5D0.b = lbl_804CB5D0.a;
    lbl_804CB5D0.a = t;
    return t;
}

/* Start the generator from the seed x: three neighbours of the start values, then up to 22 steps */
void fn_80089AA8(u32 x)
{
    u16 t[8] = {0xA36E, 0x924E, 0xB784, 0x4F67, 0x8092, 0x592D, 0x8E70, 0xA794}; /* start values */
    u32 m = x % 7;
    int n;
    lbl_804CB5D0.a = t[m & 7];
    lbl_804CB5D0.b = t[(m + 1) & 7];
    lbl_804CB5D0.c = t[(m + 2) & 7];
    for (n = x % 23; n > 0; n--) {
        rnd();
    }
}

int fn_80089C1C(void)
{
    return rnd() * 100 / 0x10000;
}

int fn_80089C88(int n)
{
    return rnd() * n / 0x10000;
}

int fn_80089CF4(int a, int b)
{
    return a + rnd() * (b - a) / 0x10000;
}

BOOL fn_80089D68(int v)
{
    return (int)(rnd() * 100 / 0x10000) < v;
}

BOOL fn_80089DE8(int v)
{
    int a = rnd() * 100 / 0x10000;
    a += rnd() * 100 / 0x10000;
    return (a >> 1) < v;
}

u32 fn_80089ED0(void)
{
    u32 x = lbl_804CB5D8 * 4 + 2;
    x *= x + 1;
    x >>= 2;
    lbl_804CB5D8 = x;
    return x;
}

}
