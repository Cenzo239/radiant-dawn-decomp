/* Menu window input: moves the cursor of a grid menu, plays the cursor hooks. */
#include "game/rO_80065D64/menu.h"
#pragma auto_inline off

extern "C" {
extern u8* fn_80085EF8(int);

class Input {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual u32 v3C();
    virtual void v40();
    virtual void v44();
    virtual u32 v48();
};
extern u32 lbl_804CB700;
extern Input* lbl_804CB5B8;
extern u8 lbl_8041EB20[];
extern int fn_801A2224(u8*);
extern void fn_801A1DCC(u8*, void*, f32, f32);
extern void fn_801A1F64(u8*, void*, f32, f32);
extern void fn_80253EE4(void*, f32);

/* Both loads come before the first branch. Only the second one is ordered (volatile). */
static inline BOOL Blocked(void) {
    u32 f1 = lbl_804CB700;
    u32 f2 = *(volatile u32*)&lbl_804CB700;
    BOOL r = 0;
    if ((f1 & 0x10) && !(f2 & 0x20)) {
        r = 1;
    }
    return r;
}
static inline int RowsOf(MenuBase* m) {
    int r = m->rows;
    return r;
}

void fn_80069428(MenuBase* m, Widget* w) {
    u32 keys;
    int cols;
    s16 n;
    s16 row;
    s16 col;
    int rows;
    cols = m->cols;
    rows = RowsOf(m);
    n = w->n;
    row = (s8)w->cur / cols;
    col = (s8)w->cur % cols;
    if (!Blocked()) {
        u32 trig;
        keys = lbl_804CB5B8->v3C();
        trig = lbl_804CB5B8->v48();
        w->prev = w->cur;
        if (rows > 1) {
            if (keys & 0x100001) {
                if (row == 0) {
                    if (keys == trig) {
                        w->cur += (rows - 1) * cols;
                        if ((s8)w->cur > n - 1) {
                            w->cur = n - 1;
                        }
                    }
                } else {
                    w->cur -= cols;
                }
            } else if (keys & 0x200002) {
                if (row == rows - 1) {
                    if (keys == trig) {
                        w->cur -= (rows - 1) * cols;
                    }
                } else {
                    w->cur += cols;
                    if ((s8)w->cur > n - 1) {
                        w->cur = n - 1;
                    }
                }
            }
        }
        if (keys & 0x800008) {
            if (col == 0) {
                if (keys == trig) {
                    w->cur += cols - 1;
                    if ((s8)w->cur > n - 1) {
                        w->cur = n - 1;
                    }
                }
            } else {
                w->cur--;
            }
        } else if (keys & 0x400004) {
            if (col == cols - 1) {
                if (keys == trig) {
                    w->cur -= cols - 1;
                }
            } else if ((s8)w->cur == n - 1) {
                if (keys == trig) {
                    w->cur -= col;
                }
            } else {
                w->cur++;
                if ((s8)w->cur > n - 1) {
                    w->cur = n - 1;
                }
            }
        }
        if ((s8)w->cur != (s8)w->prev) {
            Widget* it = (Widget*)fn_80085EF8(w->ids[(s8)w->prev]);
            it->obj->v48(w, it);
            it = (Widget*)fn_80085EF8(w->ids[(s8)w->cur]);
            it->obj->v44(w, it);
            if (fn_801A2224(lbl_8041EB20)) {
                it = (Widget*)fn_80085EF8(w->ids[(s8)w->cur]);
                f32 x = w->x + it->x;
                it = (Widget*)fn_80085EF8(w->ids[(s8)w->cur]);
                f32 y = w->y + it->y;
                void* p = ((Widget*)fn_80085EF8(w->ids[(s8)w->cur]))->obj->v10();
                if (p != 0) {
                    fn_801A1DCC(lbl_8041EB20, p, x, y);
                } else {
                    it = (Widget*)fn_80085EF8(w->ids[(s8)w->cur]);
                    fn_801A1F64(lbl_8041EB20, it->obj->v4C(it), x, y);
                }
            }
            if (m->v88()) {
                fn_80253EE4(m->v88(), 0.0f);
            }
        }
    }
}
}
