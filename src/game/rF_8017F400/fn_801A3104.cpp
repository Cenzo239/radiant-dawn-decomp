#include "game/rF_8017F400/u_801A2588.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D10C) */
extern "C" {
extern const char* fn_800D0864(const char*);
#if TARGET_PC
extern FE10_PROTO char * fn_800CEB4C(void);
extern FE10_PROTO char * fn_800CEC24(void);
extern FE10_PROTO char * fn_800CF53C(void);
extern FE10_PROTO char * fn_800CF3A4(void);
#else
extern int fn_800CEB4C(void);
extern int fn_800CEC24(void);
extern int fn_800CF53C(void);
extern int fn_800CF3A4(void);
#endif
extern int fn_80290DDC(char*, const char*, ...);
extern void fn_80006A2C(void**);
extern char* strcpy(char*, const char*);
extern char* fn_80291110(char*, const char*);
extern void fn_801C6EAC(const char*, const char*, char*);
extern void fn_800068A0(void**, char*);

#pragma use_lmw_stmw on
void fn_801A3104(void) {
    PicRoom* d = lbl_804CB94C;
    int z = 0;
    PicEntry* q = lbl_80388AA0;
    d->show = 3;
    lbl_804CB94C->help[0] = z;
    d->list = q;
    d->count = z;
    for (; q->person; q++) d->count++;
    {
    int r = d->count / 3;
    if (d->count % 3 > 0) r++;
    d->height = r * 0x1C + 0x30;
    if (d->height > 0xF0) d->height = 0xF0;
    }
    {
    int i;
    int z2 = 0;
    i = lbl_804CB94C->sel - lbl_804CB94C->scrollTo * 3;
    lbl_804CB94C->moveTime = z2;
    lbl_804CB94C->x = (i % 3) * 0x92 + 0x4D;
    lbl_804CB94C->y = (i / 3) * 0x1C + 0x98;
    fn_80290DDC(lbl_804CB94C->help, "%s%s %s%s %s%s", fn_800CF53C(), fn_800D0864("MIR_SELECT"), fn_800CEC24(), fn_800D0864("MIR_END"), fn_800CEB4C(), fn_800D0864("MIR_DECIDE"));
    if (lbl_804CB94C->pic) {
        fn_80006A2C(&lbl_804CB94C->pic);
        lbl_804CB94C->pic = (void*)z2;
    }
    if (lbl_804CB94C->oldPic) {
        fn_80006A2C(&lbl_804CB94C->oldPic);
        lbl_804CB94C->oldPic = 0;
    }
    }
}
#pragma use_lmw_stmw on
void fn_801A3898(void) {
    char buf[0x48];
    PicRoom* d = lbl_804CB94C;
    int z = 0;
    d->show = 4;
    lbl_804CB94C->help[0] = z;
    fn_80290DDC(lbl_804CB94C->help, "%s%s %s\x81\x5E%s%s", fn_800CF3A4(), fn_800D0864("MIR_SELECT"), fn_800CEB4C(), fn_800CEC24(), fn_800D0864("MIR_RETURN")); /* with a wide slash */
    if (lbl_804CB94C->oldPic) {
        fn_80006A2C(&lbl_804CB94C->oldPic);
        lbl_804CB94C->oldPic = (void*)z;
    }
    lbl_804CB94C->oldPic = lbl_804CB94C->pic;
    strcpy(buf, "illust/akatuki/");
    fn_80291110(buf, d->list[lbl_804CB94C->sel].file);
    fn_801C6EAC(buf, ".cms", buf);
    fn_800068A0(&lbl_804CB94C->pic, buf);
}
#pragma use_lmw_stmw off
}
