#include "game/rF_8017F400/u_801A4068.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D22C) */

extern "C" {

extern u32 lbl_804CB700;
extern void* fn_8013B9A8(void);
extern void fn_80138D6C(void* p);
extern void fn_80006EE0(void* p);
extern void fn_80006A2C(void* p);
extern void fn_80250D64(int a, f32 x, f32 y);
extern void fn_800E4548(void);
extern void fn_80078E24(void* p);
extern int fn_801D09F0(void);
extern void fn_801A6BFC(void);
extern void fn_801C6EAC(const char* a, const char* b, char* out);
extern void fn_800068EC(void* res, const char* path, int flags);
extern f32 fn_8017F68C(int a, f32 x, f32 y, f32 t, f32 d);
extern void fn_80083B78(void* p);
extern void* fn_8009E898(void);
extern void fn_801389C0(void* p, u16 a, int b, void* c);
extern int fn_800C7F90(void);
extern void* fn_80081194(void* cls, void* parent);
extern void* fn_80081050(void* cls, void* parent);
extern void* fn_80078CCC(u32 size, const char* tag, int arg);
extern void memset(void* p, int v, u32 n);
extern void fn_80185720(void);
extern void* fn_80085708(const char* name);

void fn_801A77A0(JyokyoProc* p) {
    if (lbl_804CB964->done == 0) {
        fn_80138D6C(fn_8013B9A8());
        if (lbl_804CB964->model != NULL) {
            fn_80006EE0(lbl_804CB964->model);
        }
        if (lbl_804CB964->arch != NULL) {
            fn_80006A2C(&lbl_804CB964->arch);
        }
        fn_80250D64(6, 1.0f, 250.0f);
        fn_800E4548();
        lbl_804CB964->done = 1;
        fn_80078E24(p->d);
        p->d = NULL;
        lbl_804CB964 = NULL;
        lbl_804CB960 = NULL;
    }
}

void fn_801A7840(void) {
    char path[0x80];
    lbl_804CB964->show = 0;
    lbl_804CB964->state = 0;
    lbl_804CB964->timer = 0;
    lbl_804CB964->arch = NULL;
    lbl_804CB964->cur = NULL;
    lbl_804CB964->moveTime = 0;
    lbl_804CB964->alpha = 0;
    lbl_804CB964->infoAlpha = 0;
    lbl_804CB964->blink = 0;
    if (fn_801D09F0() == 0) {
        lbl_804CB964->mapWidth = 0x138;
    } else {
        lbl_804CB964->mapWidth = 0xEE;
    }
    fn_801A6BFC();
    lbl_804CB964->arch = NULL;
    fn_801C6EAC("window/jyokyo/jyokyo", ".cms", path);
    fn_800068EC(&lbl_804CB964->arch, path, 0x2080);
}

void fn_801A790C(void) {
    Jyokyo* d = lbl_804CB964;
    switch (d->state) {
    case 0:
        if (lbl_804CB700 & 0x8001) {
            d->state = 5;
            lbl_804CB964->timer = 0;
        } else {
            d->timer++;
            lbl_804CB964->alpha = fn_8017F68C(0, 0.0f, 255.0f, lbl_804CB964->timer, 30.0f);
            if (lbl_804CB964->timer >= 30) {
                lbl_804CB964->state = 5;
                lbl_804CB964->timer = 0;
            }
        }
        break;
    case 5:
        break;
    case 10:
        if (lbl_804CB700 & 0x8001) {
            fn_80083B78(d);
        } else {
            d->timer++;
            lbl_804CB964->alpha = fn_8017F68C(0, 255.0f, 0.0f, lbl_804CB964->timer, 30.0f);
            if (lbl_804CB964->timer >= 30) {
                fn_80083B78(lbl_804CB964);
            }
        }
        break;
    }
}

void fn_801A7A80(JyokyoProc* p) {
    if (lbl_804CB964->arch != NULL) {
        fn_80006A2C(&lbl_804CB964->arch);
    }
    fn_800E4548();
    fn_80078E24(p->d);
    p->d = NULL;
    lbl_804CB964 = NULL;
    lbl_804CB960 = NULL;
}

void fn_801A7ADC(void) {
    void* a = fn_8009E898();
    fn_801389C0(fn_8013B9A8(), lbl_804CB964->mapWidth, 0x106, a);
}

void fn_801A7B20(void* parent) {
    if (fn_800C7F90() == 0 && fn_8013B9A8() != NULL) {
        lbl_804CB960 = (JyokyoProc*)fn_80081194(lbl_80388DF8, parent);
        lbl_804CB960->d = (Jyokyo*)fn_80078CCC(0x35C, "", 0);
        lbl_804CB964 = lbl_804CB960->d;
        memset(lbl_804CB964, 0, 0x35C);
        fn_80185720();
    }
}

void fn_801A7BB0(void) {
    fn_80081194(lbl_80388ED0, fn_8009E898());
}

void fn_801A7BE0(void* parent) {
    lbl_804CB960 = (JyokyoProc*)fn_80081050(lbl_80388E94, parent);
    lbl_804CB960->d = (Jyokyo*)fn_80078CCC(0x35C, "", 0);
    lbl_804CB964 = lbl_804CB960->d;
    memset(lbl_804CB964, 0, 0x35C);
}

void fn_801A7C48(void) {
    JyokyoProc* p = (JyokyoProc*)fn_80085708("E_JyokyoMap");
    if (p != NULL) {
        p->d->state = 10;
    }
}

void fn_801A7C88(void) {
    JyokyoProc* p = (JyokyoProc*)fn_80085708("E_JyokyoMap");
    if (p != NULL) {
        p->d->show |= 1;
    }
}

void fn_801A7CCC(void) {
    JyokyoProc* p = (JyokyoProc*)fn_80085708("E_JyokyoMap");
    if (p != NULL) {
        p->d->show |= 4;
    }
}

void fn_801A7D10(void) {
    fn_80138D6C(fn_8013B9A8());
}

}
