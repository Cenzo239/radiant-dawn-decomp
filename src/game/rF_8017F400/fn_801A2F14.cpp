/* EXACT (round 23a): fn_801A2F14 alone, from wip/fn_801A2F14.cpp (fn_801A3104 and fn_801A3898 stay there); the shared zero is an s16 local. */
#include "game/rF_8017F400/u_801A2588.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D10C) */
extern "C" {
/* illustration room (MIR_*) mode setup */
typedef struct C4 { u8 r, g, b, a; } C4;
extern char lbl_804CA798[8];
extern void* fn_80078CCC(u32, void*, int);
extern void* fn_80179660(void*);
extern void fn_801798A8(void*, int);
extern const u8* fn_800CD204(int);
extern void fn_80179A58(void*, C4);
extern void fn_801C6EAC(const char*, const char*, char*);
extern void fn_800068A0(void*, const char*);
extern void fn_802639D0(void);

void fn_801A2F14(void) {
    char path[0x60];
    PicRoom* g = lbl_804CB94C;
    s16 z = 0;
    lbl_804CB94C->oldPic = (void*)z;
    lbl_804CB94C->pic = (void*)z;
    lbl_804CB94C->show = z;
    lbl_804CB94C->sel = z;
    lbl_804CB94C->x = -100;
    lbl_804CB94C->y = -100;
    lbl_804CB94C->help[0] = z;
    g->scrollTo = z;
    g->scrollFrom = z;
    g->scroll = z;
    g->scrollTime = z;
    {
    void* m = fn_80078CCC(0x2C, lbl_804CA798, 0);
    if (m) m = fn_80179660(m);
    lbl_804CB94C->bar = (PicBar*)m;
    }
    fn_801798A8(lbl_804CB94C->bar, 1);
    fn_80179A58(lbl_804CB94C->bar, *(C4*)fn_800CD204(4));
    lbl_804CB94C->moveTime = 4;
    lbl_804CB94C->fromX = lbl_804CB94C->x;
    lbl_804CB94C->fromY = lbl_804CB94C->y;
    lbl_804CB94C->toX = -100;
    lbl_804CB94C->toY = -100;
    fn_801C6EAC("window/illustroom/illustroom", ".cms", path);
    fn_800068A0(lbl_804CB94C, path);
    fn_802639D0();
}

}
