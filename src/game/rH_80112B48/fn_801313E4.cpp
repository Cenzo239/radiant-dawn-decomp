/* Start, play and end of a camera script (process lbl_80385E68, fn_80131294.cpp), 801313E4..80131534. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_803692C0) */

extern "C" {

#if TARGET_PC
extern u8 lbl_80385E68[];
#else
extern void* lbl_80385E68[12];
#endif
extern void* fn_80081050(void*, void*);
extern void* fn_80083B84(void*);
extern void fn_80083DC4(void*, int);
extern void fn_800846BC(void*);
extern void* fn_80078CCC(int, const char*, int);
extern void fn_8013067C(void*, int);
extern void fn_80130BB4(void*, f32);

struct Fx {
    u8 pad0[0x34];
    void* v34;
    int v38;
    u8 v3C;
    u8 pad3D[3];
    void* v40;
    u8 v44;
    u8 v45;
};

#if !TARGET_PC
/* The string pool of the original file. Functions of the DOL use only its empty string (+0x17, fn_801313E4); the other 13
   were left by functions the link dropped: a turn of the camera with its sound, and the development tool that saves a
   screenshot or sends it to the host PC ("FIO server"), with its messages. This dead helper (force_active off,
   dead-stripped; declared, so the TU generator keeps it) makes them all in order. */
void fe10_pool_order_801313E4(const char** s);
#pragma push
#pragma force_active off
void fe10_pool_order_801313E4(const char** s) {
    s[0] = "SFX_SYS_CAMERA_ROTATE1";
    s[1] = "";
    s[2] = "C:\\GCN_FE10_%04d%02d%02d_%02d%02d%02d.bmp";
    s[3] = "wb";
    /* "connecting to the host" */
    s[4] = "\x83\x7A\x83\x58\x83\x67\x82\xC6\x82\xCC\x90\xDA\x91\xB1\x82\xF0\x8A\x6D\x97\xA7\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7";
    /* "please wait" */
    s[5] = "\x82\xB5\x82\xCE\x82\xE7\x82\xAD\x82\xA8\x91\xD2\x82\xBF\x82\xAD\x82\xBE\x82\xB3\x82\xA2";
    /* "sending the screenshot to the host" */
    s[6] = "\x83\x58\x83\x4E\x83\x8A\x81\x5B\x83\x93\x83\x56\x83\x87\x83\x62\x83\x67\x82\xF0\x83\x7A\x83\x58\x83\x67\x82\xD6"
           "\x93\x5D\x91\x97\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7";
    /* "sending the file..." */
    s[7] = "\x83\x74\x83\x40\x83\x43\x83\x8B\x93\x5D\x91\x97\x92\x86...";
    /* "the screenshot is saved" */
    s[8] = "\x83\x58\x83\x4E\x83\x8A\x81\x5B\x83\x93\x83\x56\x83\x87\x83\x62\x83\x67\x82\xF0\x95\xDB\x91\xB6\x82\xB5\x82\xDC\x82\xB5\x82\xBD";
    /* "no contact with the FIO server" */
    s[9] = "FIO\x83\x54\x81\x5B\x83\x6F\x82\xC6\x82\xCC\x92\xCA\x90\x4D\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD";
    /* "check the connection between host and target" */
    s[10] = "\x83\x7A\x83\x58\x83\x67\x82\xC6\x83\x5E\x81\x5B\x83\x51\x83\x62\x83\x67\x82\xCC\x90\xDA\x91\xB1\x82\xF0"
            "\x8A\x6D\x94\x46\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2";
    /* "whether the FIO server is running on the host" */
    s[11] = "FIO\x83\x54\x81\x5B\x83\x6F\x82\xAA\x83\x7A\x83\x58\x83\x67\x8F\xE3\x82\xC5\x93\xAE\x8D\xEC\x82\xB5\x82\xC4\x82\xA2\x82\xE9\x82\xA9";
    /* "please check" */
    s[12] = "\x8A\x6D\x94\x46\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2";
    s[13] = "c:\\rec\\m%05d.bmp";
}
#pragma pop
#endif

void fn_801313E4(void* parent) {
    Fx* p = (Fx*)fn_80081050(lbl_80385E68, parent);
    p->v40 = fn_80078CCC(0xa00, "", 0);
    p->v44 = 0;
    p->v45 = 0;
    p->v34 = 0;
    p->v3C = 0;
}

void fn_8013144C(u32 k) {
    void* p = fn_80083B84(lbl_80385E68);
    if (p) {
        fn_8013067C(p, (u8)k);
    }
}

void fn_80131490(void) {
    Fx* p = (Fx*)fn_80083B84(lbl_80385E68);
    if (p) {
        p->v44 = 0;
        p->v3C = 0;
        fn_80083DC4(p, 0);
    }
}

void fn_801314D4(void) {
    fn_800846BC(lbl_80385E68);
}

void fn_801314E0(void) {
    Fx* p = (Fx*)fn_80083B84(lbl_80385E68);
    if (p) {
        fn_80130BB4(p, p->v38);
    }
}

BOOL fn_80131534(void) {
    Fx* p = (Fx*)fn_80083B84(lbl_80385E68);
    if (p && p->v3C == 0) {
        return 1;
    }
    return 0;
}

}
