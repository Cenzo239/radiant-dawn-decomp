/* fn_801A6F54: sets the screen up: the picture of the small map, all four sides shown (from top to bottom 0, 3, 1, 2),
   the lines of their windows, the files. */
#include "game/rF_8017F400/u_801A4068.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D22C) */
extern "C" {
extern u8 lbl_803CAB38[];
extern void fn_8006074C(u8*);
extern int fn_801D09F0(void);
extern int fn_80060960(void);
extern void* fn_8013B9A8(void);
extern void fn_80138A78(void*, f32, f32, f32, f32, f32, f32, void*);
extern void fn_801389C0(void*, u16, int, void*);
extern void fn_801A6BFC(void);
extern void fn_80250D64(int, f32, f32);
extern void fn_801C6EAC(const char*, const char*, char*);
extern void fn_800068EC(void**, char*, int);
extern void fn_80253EE4(const char*, f32);

void fn_801A6F54(void) {
    char buf[0x80];
    int z;
    fn_8006074C(lbl_803CAB38);
    if (fn_801D09F0() == 0) lbl_804CB964->mapWidth = 0x138;
    else lbl_804CB964->mapWidth = 0xEE;
    if (lbl_803CAB38[0x10] == 7) {
        if (fn_80060960()) fn_80138A78(fn_8013B9A8(), 15.0f, 12.0f, 28.0f, 22.0f, lbl_804CB964->mapWidth, 262.0f, lbl_804CB960);
        else fn_80138A78(fn_8013B9A8(), 24.5f, 35.0f, 27.0f, 18.0f, lbl_804CB964->mapWidth, 262.0f, lbl_804CB960);
    } else {
        fn_801389C0(fn_8013B9A8(), lbl_804CB964->mapWidth, 0x106, lbl_804CB960);
    }
    z = 0;
    lbl_804CB964->show = 0xF;
    lbl_804CB964->state = z;
    lbl_804CB964->timer = z;
    lbl_804CB964->arch = (void*)z;
    lbl_804CB964->cur = (JyokyoLine*)z;
    lbl_804CB964->moveTime = z;
    lbl_804CB964->alpha = 0xFF;
    lbl_804CB964->infoAlpha = z;
    lbl_804CB964->blink = z;
    lbl_804CB964->order[0] = z;
    lbl_804CB964->order[1] = 3;
    lbl_804CB964->order[2] = 1;
    lbl_804CB964->order[3] = 2;
    fn_801A6BFC();
    fn_80250D64(6, 0.5f, 250.0f);
    lbl_804CB964->done = z;
    lbl_804CB964->arch = (void*)z;
    fn_801C6EAC("window/jyokyo/jyokyo", ".cms", buf);
    fn_800068EC(&lbl_804CB964->arch, buf, 0x2080);
    fn_80253EE4("SFX_SYS_STATE_WINDOW_OPEN1", 0.0f);
}
}
