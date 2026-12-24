#include "game/rF_8017F400/u_801A2588.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D10C) */

extern "C" {

extern void fn_80263A80(void);
extern void fn_80006A2C(void* handle);
extern void fn_80078E24(void* p);
extern void* fn_80078CCC(u32 size, const char* tag, int arg);
extern void* fn_80081194(void* script, void* parent);

void fn_801A3068(void)
{
    fn_80263A80();
    if (lbl_804CB94C->pic != NULL) {
        fn_80006A2C(&lbl_804CB94C->pic);
        lbl_804CB94C->pic = NULL;
    }
    if (lbl_804CB94C->oldPic != NULL) {
        fn_80006A2C(&lbl_804CB94C->oldPic);
        lbl_804CB94C->oldPic = NULL;
    }
    fn_80006A2C(lbl_804CB94C);
    if (lbl_804CB94C->bar != NULL) {
        lbl_804CB94C->bar->destroy(1);
    }
    fn_80078E24(lbl_804CB94C);
    lbl_804CB94C = NULL;
}

void fn_801A3F9C(void* parent)
{
    lbl_804CB948 = (PicProc*)fn_80081194(lbl_80388D50, parent);
    lbl_804CB948->room = (PicRoom*)fn_80078CCC(0x98, "", 0);
    lbl_804CB94C = lbl_804CB948->room;
}

}
