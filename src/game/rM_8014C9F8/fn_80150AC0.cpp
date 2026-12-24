/* Talk window: text lines, fades, page advance. 80150AC0..801520C0. */
#include "game/rM_8014C9F8/u_80150AC0.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the names of the scripts and the sound name are .rodata (lbl_8036A028..) */

extern "C" {

extern void* fn_80079150(int);
extern void fn_80079210(void*);
extern void fn_80079474(void*);
extern Proc* fn_800811E4(void*, void*);
extern void* fn_800D4188(void*, void*);
extern void fn_800D3BCC(void*, int);
extern void fn_800D3C90(void*, int);
extern void fn_80253EE4(const char*, f32); /* play a sound */
extern void fn_803080DC(int, int, int, int);
extern void fn_801D0940(int, int, int, int);
extern void fn_80150790(void*);
extern void DCFlushRange(void*, u32);
extern void fn_801516AC(WinFade* f); /* in a file of its own */

class Pad5B8 {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual u32 v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual u32 v48();
};
extern Pad5B8* lbl_804CB5B8;

void fn_80150AC0(Win* w, s16 x, s16 y) {
    w->x = x;
    w->y = y;
}
void fn_80150ACC(Win* w, s8 v) { w->lineH = v; }
void fn_80150AD4(Win* w, s8 v) { w->rows = v; }
void fn_80150ADC(Win* w, s16 v) { w->w = v; }
void fn_80150AE4(Win* w, u8 v) { w->speed = v; }
void fn_80150AEC(Win* w, void* o, s16 x, s16 y) {
    w->obj = o;
    w->objx = x;
    w->objy = y;
}
void fn_80150AFC(Win* w, int x, int y) {
    if (x >= 0) {
        w->objx = x;
    }
    if (y >= 0) {
        w->objy = y;
    }
}
void fn_80150B18(Win* w, u8 v) { w->style = v; }


void fn_80150B4C(Win* w) {
    w->lineH = 0x1C;
    w->rows = 4;
    w->head = 0;
    w->tail = 0;
    w->reveal = 0;
    w->speed = w->lineH / 4;
    w->style = 1;
    w->b57 = 0;
    w->x = 0x20;
    w->y = 0x20;
    w->w = 400;
    w->h = w->lineH * w->rows;
    w->alpha = 0;
    w->bright = 0xFF;
    Color c = {0xFF, 0xFF, 0xFF, 0xFF};
    w->col = c;
}

Win* fn_80150BE8(Win* w) {
    int i;
    fn_80150B4C(w);
    for (i = 0; i < 8; i++) {
        TLine* l = (TLine*)fn_80079150(0x44);
        if (l != NULL) {
            l->clear();
        }
        w->lines[i] = l;
    }
    return w;
}

void fn_80150C68(Win* w) {
    int i;
    for (i = 0; i < 8; i++) {
        fn_80079210(w->lines[i]);
        w->lines[i] = NULL;
    }
}

extern void fn_80021BF4(int);
extern void fn_80022158(int, int, int);
extern void fn_80021C34(int);
extern void fn_80312D2C(f32, f32, f32, f32, f32, f32, f32, f32, void*);
extern void fn_80307F10(void*, int, int);
extern void fn_80021F7C(int, int, int, int);
extern void fn_80021BA4(int, int, int, int);
extern void fn_80021CB4(int, int, int, int);
extern void fn_80021E20(int, int, int, int, int);
extern void fn_80021D18(int, int, int, int, int, int);
extern void fn_80021E8C(int, int, int, int, int);
extern void fn_80021D9C(int, int, int, int, int, int);
extern void fn_80306FD8(int, int, int, int, int);
extern void fn_80305A40(void*, void*, int, int, int, int, int, int);
extern void fn_80305C94(void*, f32, f32, f32, int, int, int, int, int);
extern void fn_80022254(void*, int);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
Dissolve* lbl_804CB8A8;
#endif

void fn_80150CC4(u32 flag) {
    char mtx[0x30];
    char tex[0x20];
    if (!(flag & 0x1000)) {
        fn_80021BF4(1);
        fn_80022158(1, 0, 0);
    } else {
        fn_80021C34(2);
        fn_80312D2C(-8.0f, 8.0f, -16.0f, 16.0f, 0.5f, 0.5f, 0.5f, 0.5f, mtx);
        fn_80307F10(mtx, 0x21, 1);
        fn_80021F7C(1, 1, 0, 0x21);
        fn_80021F7C(0, 1, 4, 0x1E);
        fn_80021BA4(1, 4, 5, 0);
        fn_80021BF4(2);
        fn_80021CB4(0, 0, 0, 4);
        fn_80021E20(0, 0xF, 0xF, 0xF, 0xA);
        fn_80021D18(0, 0, 0, 0, 1, 0);
        fn_80021E8C(0, 7, 4, 5, 7);
        fn_80021D9C(0, 0, 0, 0, 1, 0);
        fn_80022158(1, 0, 1);
        fn_80306FD8(1, 0, 0, 0, 0);
        fn_80021CB4(1, 1, 1, 0xFF);
        fn_80021E20(1, 0xF, 0xF, 0xF, 0);
        fn_80021D18(1, 0, 0, 0, 1, 0);
        fn_80021E8C(1, 7, 4, 0, 7);
        fn_80021D9C(1, 0, 0, 0, 1, 0);
        if (lbl_804CB8A8 != NULL) {
            fn_80305A40(tex, lbl_804CB8A8->tex, 0x20, 0x10, 1, 1, 1, 0);
            fn_80305C94(tex, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0);
            fn_80022254(tex, 1);
        }
    }
}

void fn_80151328(void* unused, s16* r) {
    if (lbl_804CB878.has(0x200000)) {
        fn_801D0940(r[0], r[1], r[2], r[3]);
    } else {
        fn_803080DC(r[0], r[1], r[2], r[3]);
    }
}

void fn_80151360(Win* w, u8 c) {
    if (!(lbl_804CB878.has(0x100000))) {
        TLine* l = w->lines[w->tail % w->rows];
        *l->end++ = c;
        *l->end = 0;
    }
}

void fn_801513B0(Win* w) {
    w->tail++;
    if (w->tail > 0x60) {
        w->tail -= 0x40;
        w->head -= 0x40;
    }
}

BOOL fn_801513E4(Win* w) {
    return w->tail - w->head >= w->rows;
}

#if TARGET_PC
extern u8 lbl_80386DF0[];
#else
/* a talk window: no code of its own, stays until fn_80081A90 */
#pragma push
#pragma pool_strings off /* the name of a script is an object of its own, in front of the pool */
void* lbl_80386DF0[] = {(void*)0x2003, (void*)"E_TalkWindow", (void*)0x100B, 0};
#pragma pop
#endif

void
#if TARGET_PC
*
#endif
fn_80151414(void* p) {
#if TARGET_PC
return fn_80081050(lbl_80386DF0, p);
#else
fn_80081050(lbl_80386DF0, p);
#endif
}

void fn_80151424(WinFade* f) {
    f->c++;
    f->win->col.a = fn_8017F68C(0, f->a, f->b, f->c, f->d);
    if (f->c >= f->d) {
        fn_80083B78(f);
    }
}

void fn_801514E8(WinFade* f) {
    f->win->col.a = 0xFF;
    WinClear(f->win);
}

#if TARGET_PC
extern u8 lbl_80386E00[];
#else
/* fades the text of a window out, then clears its lines */
#pragma push
#pragma pool_strings off
void* lbl_80386E00[] = {(void*)0x2003, (void*)"E_TalkFader", (void*)0x201A, (void*)fn_80151424,
                        (void*)0x200F, (void*)fn_801514E8, 0};
#pragma pop
#endif

void fn_80151548(Win* w, void* parent) {
    lbl_804CB878.w &= ~0x200;
    if (lbl_804CB700.has(3)) {
        WinClear(w);
    } else {
        WinFade* f = (WinFade*)fn_80081194(lbl_80386E00, parent);
        f->win = w;
        f->a = 0xFF;
        f->b = 0;
        f->c = 0;
        f->d = 0x10;
    }
}

void fn_80151600(WinFade* f) {
    if (f->c != 0) {
        WinClear(f->win);
    } else {
        WinNext(f->win);
    }
}

#if TARGET_PC
extern u8 lbl_80386E1C[];
#else
/* moves the text up, then drops the top line (WinFade.c 0) or all of them */
#pragma push
#pragma pool_strings off
void* lbl_80386E1C[] = {(void*)0x2003, (void*)"E_TalkScroller", (void*)0x201A, (void*)fn_801516AC,
                        (void*)0x200F, (void*)fn_80151600, 0};
#pragma pop
#endif

void fn_80151818(Win* w, void* parent) {
    if (lbl_804CB700.has(3)) {
        WinNext(w);
    } else {
        WinFade* f = (WinFade*)fn_80081194(lbl_80386E1C, parent);
        u8 sp = w->speed;
        f->b = sp;
        f->a = w->lineH;
        f->win = w;
        f->sleep = sp;
        f->c = 0;
    }
}

void fn_801518C4(Win* w, void* parent) {
    lbl_804CB878.w &= ~0x200;
    if (lbl_804CB700.has(3)) {
        WinClear(w);
    } else {
        int n = w->tail + 1 - w->head;
        if (n != 0) {
            if (n > 4) {
                n = 4;
            }
            WinFade* f = (WinFade*)fn_80081194(lbl_80386E1C, parent);
            int t = n * w->speed;
            f->b = t;
            f->a = w->lineH * n;
            f->win = w;
            f->sleep = t;
            f->c = 1;
        }
    }
}

void fn_801519B8(WinFade* f) {
    fn_8014D220(&lbl_804CB878);
    if (f->b != 0) {
        f->b--;
    }
    if (fn_80148634() != 0 || (lbl_804CB878.has(4)) || f->b == 1) {
        if (!(lbl_804CB878.has(0x10000))) {
            fn_80253EE4("SFX_SYS_MSG_OK1", 0.0f);
        }
        if (f->win != NULL) {
            fn_800D3C90((void*)f->c, 8);
        }
        fn_80083B78(f);
        lbl_804CB878.w = (lbl_804CB878.w & ~0x200) | 0x800;
    } else if (!(lbl_804CB700.has(0x10)) && (lbl_804CB5B8->v48() & 0x10)) {
        fn_80150790(f);
    }
}

#if TARGET_PC
extern u8 lbl_80386E38[];
#else
/* waits for the key that turns the page, with the cursor of the window */
#pragma push
#pragma pool_strings off
void* lbl_80386E38[] = {(void*)0x2003, (void*)"E_TalkKeyWait2", (void*)0x1100A, (void*)0x201A, (void*)fn_801519B8, 0};
#pragma pop
#endif

void fn_80151AA0(Win* w, void* parent, int arg) {
    if (lbl_804CB700.has(3)) {
        return;
    }
    if (*(volatile u32*)&lbl_804CB878.w & 0x100000) {
        lbl_804CB878.w &= ~0x100000;
    } else {
        struct P : Proc {
            void* obj;
            s16 x, y;
            int arg;
            u8* sub;
        };
        s16 x;
        s16 y;
        P* p;
        void* o;
        p = (P*)fn_80081194(lbl_80386E38, parent);
        o = w->obj;
        y = w->objy;
        x = w->objx;
        p->obj = o;
        p->x = x;
        p->y = y;
        p->arg = arg;
        if (o != NULL) {
            u8* s = (u8*)fn_800D4188(o, p);
            p->sub = s;
            *(f32*)(s + 0x40) = x;
            *(f32*)(s + 0x44) = y;
            fn_800D3BCC(p->sub, 8);
        }
    }
}

void fn_80151B94(WinFade* f) {
    fn_8014D220(&lbl_804CB878);
    f->a++;
    if (f->a > f->b || (lbl_804CB700.has(3))) {
        fn_80083B78(f);
        if (f->d == 0) {
            WinClear(f->win);
        }
    } else {
        f->win->alpha = fn_8017F68C(0, f->c, f->d, f->a, f->b);
    }
}

#if TARGET_PC
extern u8 lbl_80386E50[];
#else
/* fades a whole window in or out */
#pragma push
#pragma pool_strings off
void* lbl_80386E50[] = {(void*)0x2003, (void*)"E_TWinFader", (void*)0x201A, (void*)fn_80151B94, 0, 0};
#pragma pop
#endif

void fn_80151CC4(Win* w, void* parent) {
    if (!(lbl_804CB700.has(3))) {
        WinFade* f = (WinFade*)fn_800811E4(lbl_80386E50, parent);
        f->win = w;
        f->c = w->alpha;
        f->d = 0xFF;
        f->a = 0;
        f->b = 8;
    }
}

void fn_80151D28(Win* w, void* parent) {
    if (lbl_804CB700.has(3)) {
        w->alpha = 0;
    } else {
        WinFade* f = (WinFade*)fn_800811E4(lbl_80386E50, parent);
        f->win = w;
        f->c = w->alpha;
        f->d = 0;
        f->a = 0;
        f->b = 8;
    }
}

void fn_80151D94(Proc* p) {
    fn_8014D220(&lbl_804CB878);
    fn_80148634();
    if ((lbl_804CB878.has(0x200)) || (lbl_804CB700.has(3))) {
        fn_80083B78(p);
    }
}

void fn_80151EC4(Proc* p) {
    fn_8014D220(&lbl_804CB878);
    if (lbl_804CB700.has(3)) {
        fn_80083B78(p);
    }
}

#if TARGET_PC
extern u8 lbl_80386E80[];
#else
/* plain wait: Proc.sleep counts it, fn_80151EC4 cuts it short when the talk is skipped */
void* lbl_80386E80[] = {(void*)0x201A, (void*)fn_80151EC4, 0};
#endif

void fn_80151F08(void* a, void* parent, s16 t) {
    if (!(lbl_804CB700.has(3))) {
        Proc* p = fn_80081194(lbl_80386E80, parent);
        p->sleep = t;
    }
}

#pragma push
#pragma use_lmw_stmw on
void fn_80151F4C(Dissolve* d) {
    int i;
    for (i = 0; i < 8; i++) {
        d->tex[d->order[d->pos++]] = 0xFF;
    }
    DCFlushRange(d->tex, 0x200);
    if (--d->left == 0) {
        fn_80083B78(d);
    }
}

#pragma pop

void fn_80152080(Dissolve* d) {
    fn_80079474(d->order);
    fn_80079474(d->tex);
    lbl_804CB8A8 = NULL;
}

}
