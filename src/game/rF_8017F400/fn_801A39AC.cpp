/* fn_801A39AC: keys while a picture is on the screen (back to the list, or on to the previous or next known person). */
#include "game/rF_8017F400/u_801A2588.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D10C) */
extern "C" {
class Pad { public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38();
    virtual u32 trig();
    virtual void v40(); virtual void v44();
    virtual u32 held();
};
extern Pad* lbl_804CB5B8;
extern int fn_800C7F90(void);
extern int fn_8025F6A0(const char*);
extern void fn_80253EE4(const char*, f32);
extern void fn_80083DC4(void*, int);
extern void fn_800C835C(int, int);

static inline int Rows(PicRoom* d, int& q) {
    q = d->count / 3;
    if (d->count % 3 > 0) q++;
    return q;
}
#define ST(o, to, a, v) \
    o->scrollFrom = o->scroll; \
    a = to; \
    o->scrollTo = a; \
    o->scrollLength = 0; \
    o->scrollTime = 0; \
    v = to; \
    o->scrollFrom = v; \
    o->scroll = v;
static inline void Clamp(PicRoom* d) {
/*P*/
    PicRoom* o;
    s16 a;
    s16 a2;
    PicRoom* p;
    s16 sl;
    int q;
    s16 v2;
    s16 v;
    int z;
/*E*/
    while ((o = lbl_804CB94C)->sel / 3 - d->scroll <= 0.0f && d->scroll > 0.0f) {
        { f32 t1 = d->scroll - 1.0f; ST(o, t1, a, v) }
    }
    while ((sl = (p = lbl_804CB94C)->sel) / 3 - d->scroll >= 6.0f && d->scroll < Rows(d, q) - 7) {
        { f32 t2 = 1.0f + d->scroll; ST(p, t2, a2, v2) }
    }
    {
    int k;
   int x2=lbl_804CB94C->scrollTo; lbl_804CB94C->moveTime=0;
    k = sl - x2*3;
    lbl_804CB94C->x = (k % 3) * 0x92 + 0x4D;
    lbl_804CB94C->y = (k / 3) * 0x1C + 0x98;
    fn_80253EE4("SFX_SYS_INFO_WINDOW_SELECT1", 0.0f);
    fn_80083DC4(lbl_804CB948, 2);
    }
}
void fn_801A39AC(void) {
    u32 held;
    PicRoom* d;
    u32 trig;
    d = lbl_804CB94C;
    held = lbl_804CB5B8->held();
    trig = lbl_804CB5B8->trig();
    if (((held & 0x400) && fn_800C7F90() == 0) || ((held & 0x800) && fn_800C7F90() == 0)) {
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        fn_80083DC4(lbl_804CB948, 0);
        fn_800C835C(3, 0xB4);
        return;
    }
    if ((trig & 0x800008) && fn_800C7F90() == 0) {
        do {
            lbl_804CB94C->sel--;
            if (lbl_804CB94C->sel < 0) lbl_804CB94C->sel = d->count - 1;
        } while (fn_8025F6A0(lbl_80388AA0[lbl_804CB94C->sel].person) == 0);
        Clamp(d);
    } else if ((trig & 0x400004) && fn_800C7F90() == 0) {
        do {
            lbl_804CB94C->sel++;
            if (lbl_804CB94C->sel >= d->count) lbl_804CB94C->sel = 0;
        } while (fn_8025F6A0(lbl_80388AA0[lbl_804CB94C->sel].person) == 0);
        Clamp(d);
    }
}
}
