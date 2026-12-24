/* fn_801A32BC: 3-column grid menu input. The index helpers are inlines and the scroll time goes through int and then
   s16 locals: both decide volatile registers. */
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
extern double fn_80295CF0(double);

static inline void ScrollTo(f32 to, s16 t) {
    PicRoom* o = lbl_804CB94C;
    o->scrollFrom = o->scroll;
    o->scrollTo = to;
    o->scrollLength = t;
    o->scrollTime = t;
    if (t == 0) {
        s16 v = to;
        o->scrollFrom = v;
        o->scroll = v;
    }
}
static inline int Column(int sel) { return sel % 3; }
static inline int VisibleIndex(void) { return lbl_804CB94C->sel - lbl_804CB94C->scrollTo * 3; }
#pragma use_lmw_stmw on
void fn_801A32BC(void) {
    u32 held;
    PicRoom* d;
    s16 old;
    u32 trig;
    s16 rows;

    d = lbl_804CB94C;
    held = lbl_804CB5B8->held();
    trig = lbl_804CB5B8->trig();
    old = lbl_804CB94C->sel;
    if ((held & 0x400) && fn_800C7F90() == 0) {
        if (fn_8025F6A0(lbl_80388AA0[lbl_804CB94C->sel].person) != 0) {
            fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
            fn_80083DC4(lbl_804CB948, 1);
            fn_800C835C(3, 0xB4);
        }
        return;
    }
    if ((held & 0x800) && fn_800C7F90() == 0) {
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        fn_80083DC4(lbl_804CB948, 3);
        return;
    }
    {
    int q = d->count / 3;
    if (d->count % 3 > 0) q++;
    rows = q;
    if (lbl_804CB94C->sel < 3) {
        if (held & 0x800008) {
            int m = (rows - 1) * 3;
            lbl_804CB94C->sel = m + lbl_804CB94C->sel;
            if (lbl_804CB94C->sel > d->count - 1) lbl_804CB94C->sel -= 3;
            { int n = fn_80295CF0(rows * 4); s16 t = n; ScrollTo(rows - 7, t); }
        }
    } else if (trig & 0x800008) {
        lbl_804CB94C->sel -= 3;
        if (lbl_804CB94C->sel / 3 - d->scroll <= 1.0f && d->scroll > 0.0f) {
            ScrollTo(d->scroll - 1.0f, 4);
        }
    }
    if (lbl_804CB94C->sel >= d->count - 3) {
        if (held & 0x400004) {
            int m = (1 - rows) * 3;
            lbl_804CB94C->sel = m + lbl_804CB94C->sel;
            if (lbl_804CB94C->sel < 0) lbl_804CB94C->sel += 3;
            { s16 t = fn_80295CF0(rows * 4); ScrollTo(0, t); }
        }
    } else if (trig & 0x400004) {
        lbl_804CB94C->sel += 3;
        if (lbl_804CB94C->sel / 3 - d->scroll >= 5.0f && d->scroll < rows - 7) {
            ScrollTo(1.0f + d->scroll, 4);
        }
    }
    }
    if (lbl_804CB94C->sel % 3 == 0) {
        if (held & 0x100001) lbl_804CB94C->sel += 2;
        if (lbl_804CB94C->sel >= d->count) lbl_804CB94C->sel = d->count - 1;
    } else if (trig & 0x100001) {
        lbl_804CB94C->sel--;
    }
    int c = Column(lbl_804CB94C->sel);
    PicRoom* o = lbl_804CB94C;
    if (c == 2 || o->sel == d->count - 1) {
        if (held & 0x200002) lbl_804CB94C->sel -= c;
    } else if (trig & 0x200002) {
        lbl_804CB94C->sel++;
        if (lbl_804CB94C->sel >= d->count) lbl_804CB94C->sel = d->count - 1;
    }
    if (old != lbl_804CB94C->sel) {
        int k = VisibleIndex();
        lbl_804CB94C->moveTime = 4;
        lbl_804CB94C->fromX = lbl_804CB94C->x;
        lbl_804CB94C->fromY = lbl_804CB94C->y;
        lbl_804CB94C->toX = (k % 3) * 0x92 + 0x4D;
        lbl_804CB94C->toY = (k / 3) * 0x1C + 0x98;
        fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE1", 0.0f);
    }
}
}
