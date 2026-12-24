/* fn_801A7150: keys of the screen: opens and closes the choice of a line, and moves the cursor over the lines of the
   sides' windows. */
#include "game/rF_8017F400/u_801A4068.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D22C) */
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
extern void fn_80253EE4(const char*, f32);
extern void fn_80006EE0(void*);
extern u32* fn_80006E1C(void);
extern void fn_80006F20(void*);
extern void fn_80083DC4(void*, int);

static inline void First(JyokyoSide*& p) {
    Jyokyo* d = lbl_804CB964;
    int i;
    for (i = 0; i < 4; i++) {
        p = (JyokyoSide*)((u8*)d + 0x10 + d->order[i] * 0xC4);
        if (p->n > 0) { d->cur = p->line; return; }
    }
}
static inline void Move(int t) {
    lbl_804CB964->moveTime = t;
    lbl_804CB964->fromX = lbl_804CB964->x;
    lbl_804CB964->fromY = lbl_804CB964->y;
    lbl_804CB964->toX = 10.0f + lbl_804CB964->side[lbl_804CB964->cur->side].x;
    lbl_804CB964->toY = 16.0f + lbl_804CB964->side[lbl_804CB964->cur->side].y + lbl_804CB964->cur->row * 0x18;
    fn_80253EE4("SFX_SYS_STATE_WINDOW_MOVE1", 0.0f);
    if (lbl_804CB964->cur->unit != 0) {
        if (lbl_804CB964->model != 0) fn_80006EE0(lbl_804CB964->model);
        lbl_804CB964->model = fn_80006E1C();
        lbl_804CB964->model[1] = (u32)((u8*)lbl_804CB964->cur->unit + 0x28);
        lbl_804CB964->model[0] |= 0xE001A000;
        fn_80006F20(lbl_804CB964->model);
    }
}

static inline void Up(u32 held) {
            JyokyoLine* o = lbl_804CB964->cur;
            if (o->prev != 0) {
                lbl_804CB964->cur = o->prev;
            } else if (held & 0x800008) {
                while (lbl_804CB964->cur->next != 0) lbl_804CB964->cur = lbl_804CB964->cur->next;
            }
            if (o != lbl_804CB964->cur) Move(6);
}
static inline void Dn(u32 held) {
            JyokyoLine* o = lbl_804CB964->cur;
            if (o->next != 0) {
                lbl_804CB964->cur = o->next;
            } else if (held & 0x400004) {
                while (lbl_804CB964->cur->prev != 0) lbl_804CB964->cur = lbl_804CB964->cur->prev;
            }
            if (o != lbl_804CB964->cur) Move(6);
}
void fn_801A7150(void) {
    u32 held = lbl_804CB5B8->held();
    u32 trig = lbl_804CB5B8->trig();
    switch (lbl_804CB964->state) {
    case 0:
        if (held & 0x400) {
            lbl_804CB964->state = 1;
            lbl_804CB964->timer = 0;
            {JyokyoSide* p; First(p);}
            Move(1);
            fn_80253EE4("SFX_SYS_STATE_WINDOW_SELECT1", 0.0f);
        } else if (held & 0x800) {
            fn_80083DC4(lbl_804CB960, 1);
            fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        }
        break;
    case 2:
        if (held & 0x800) {
            lbl_804CB964->state = 3;
            lbl_804CB964->timer = 6;
            fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        } else if ((trig & 0x800008) || (held & 0x800008)) {
            Up(held);
        } else if ((trig & 0x400004) || (held & 0x400004)) {
            Dn(held);
        }
        break;
    case 1:
        lbl_804CB964->timer++;
        if (lbl_804CB964->timer >= 6) lbl_804CB964->state = 2;
        break;
    case 3:
        lbl_804CB964->timer--;
        if (lbl_804CB964->timer <= 0) lbl_804CB964->state = 0;
        break;
    }
}
}
