/* The logos at the start of the game, process "E_OpeningLogo". With the drawing in fn_80175444.cpp this is one whole
 * original file, 0x80175294..0x80175E5C. The main sequence of the game (lbl_803832E0) starts it with fn_80175E04 and
 * goes on when the logos are over. Names are guesses. */
#include "game/rQ_80163178/u_80175294.h"
#pragma use_lmw_stmw on

/* The controller that the game reads (rJ_800799AC/pad.h); the functions are named after their place in the vtable */
class Pad {
public:
    virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual u32 v48(); /* buttons pressed in this frame */
};

extern "C" {

extern Pad* lbl_804CB5B8;
extern u32 lbl_804CB700; /* flags of the game */

int fn_801D09F0(void);                                        /* wide screen? */
s8 fn_80244CDC(void);                                         /* language of the console */
void fn_8023F1A0(const char* path, int flags);                /* start loading a file */
int fn_8023F880(const char* path);                            /* is it loaded? */
void fn_800068EC(void** handle, const char* path, int flags); /* open a picture file */
void fn_80006A2C(void** handle);                              /* release it */
void* fn_802356B4(void);                                      /* the frame buffer */
void fn_8033111C(int black);                                  /* VISetBlack */
void fn_80330F9C(void);                                       /* VIFlush */
void fn_80330018(void);                                       /* VIWaitForRetrace */
void fn_8030818C(int x, int y);                               /* GXSetScissorBoxOffset */
void fn_80304C74(int* color, int z);                          /* GXSetCopyClear */
void fn_80304EE4(void* dest, int clear);                      /* GXCopyDisp */
void fn_80303CB4(void);                                       /* GXDrawDone */

void fn_80175294(void);
void fn_801752E4(LogoProc* p);
void fn_8017534C(LogoProc* p);
void fn_80175414(LogoProc* p);
void fn_80175444(LogoProc* p);
void fn_80175C24(LogoProc* p);
void fn_80175C3C(LogoProc* p);
void fn_80175D20(LogoProc* p);
void fn_80175D38(LogoProc* p);
void fn_80175DC0(Proc* p);

extern const char* lbl_803878F0[7][2];
extern void* lbl_80387928[];
extern void* lbl_803879D4[];

#if !TARGET_PC /* the port takes the data objects from the dtk split */

#pragma push
#pragma readonly_strings on /* each string of the tables is a .rodata object of its own */

/* The files with the pictures, for the normal and for the wide screen, by the language of the console */
const char* lbl_803878F0[7][2] = {
    {"window/logo.cms", "window/logo_w.cms"},       /* Japanese */
    {"window/logo_en.cms", "window/logo_en_w.cms"}, /* English */
    {"window/logo_en.cms", "window/logo_en_w.cms"}, /* German */
    {"window/logo_fr.cms", "window/logo_fr_w.cms"}, /* French */
    {"window/logo_es.cms", "window/logo_es_w.cms"}, /* Spanish */
    {"window/logo_en.cms", "window/logo_en_w.cms"}, /* Italian */
    {"window/logo_en.cms", "window/logo_en_w.cms"}, /* Dutch */
};

/* The script of the process. In a command word bits 0-15 are the command and bits 16-31 its argument:
     0x2003 name                                     0x201A call every frame, until it ends the loop
     0x2005 call every frame, after the script       0x2102 screen fade: 2 in, 3 out; milliseconds
     0x200F call                                     0x1104 wait for the end of the fade
     0x100A wait (frames) */
void* lbl_80387928[] = {
    (void*)0x2003, (void*)"E_OpeningLogo",
    (void*)0x200F, (void*)fn_80175294, /* load the pictures */
    (void*)0x201A, (void*)fn_801752E4,
    (void*)0x200F, (void*)fn_8017534C,
    (void*)0x200F, (void*)fn_80175C24, /* first part: pictures 0 and 1 in turns */
    (void*)0x2005, (void*)fn_80175444, /* draw them */
    (void*)0x00022102, (void*)500,
    (void*)0x1104,
    0,                                 /* 0x3C100A: wait a second; fn_80175E40 writes the word */
    (void*)0x201A, (void*)fn_80175C3C,
    (void*)0x00032102, (void*)500,
    (void*)0x1104,
    (void*)0x2005, 0,
    (void*)0x200F, (void*)fn_80175D20, /* second part: picture 2 */
    (void*)0x2005, (void*)fn_80175444,
    (void*)0x00022102, (void*)500,
    (void*)0x1104,
    0,                                 /* 0x3C100A, as above */
    (void*)0x201A, (void*)fn_80175D38,
    (void*)0x00032102, (void*)500,
    (void*)0x1104,
    (void*)0x2005, 0,
    (void*)0x200F, (void*)fn_80175414, /* release the pictures */
    (void*)0x00022102, (void*)200,
    0,
};

/* The script of the process that makes the main sequence wait for the logos */
void* lbl_803879D4[] = {
    (void*)0x2003, (void*)"E_OpeningLogoWait",
    (void*)0x201A, (void*)fn_80175DC0,
    0,
};

#pragma pop

#endif

void fn_80175294(void) {
    fn_8023F1A0(lbl_803878F0[fn_80244CDC()][fn_801D09F0()], 0x2A0);
}

void fn_801752E4(LogoProc* p) {
    if (fn_8023F880(lbl_803878F0[fn_80244CDC()][fn_801D09F0()])) {
        fn_80083B78(p);
    }
}

void fn_8017534C(LogoProc* p) {
    int c;
    p->pic = 0;
    fn_800068EC(&p->pic, lbl_803878F0[fn_80244CDC()][fn_801D09F0()], 0xA0);
    p->page = 0;
    p->fadeLen = 15;
    p->nextPage = 0;
    p->time = 0;
    p->pageTime = 0;
    fn_8033111C(0);
    fn_8030818C(0, 0);
    c = 0;
    fn_80304C74(&c, 0xFFFFFF);
    fn_80304EE4(fn_802356B4(), 1);
    fn_80303CB4();
    fn_80330F9C();
    fn_80330018();
}

void fn_80175414(LogoProc* p) {
    fn_80006A2C(&p->pic);
    lbl_804CB700 |= 0x10000000;
}

void fn_80175C24(LogoProc* p) {
    p->page = 0;
    p->nextPage = 0;
    p->pageTime = 60;
}

/* first part: 19 seconds or until a button is pressed; the picture changes every 5 seconds */
void fn_80175C3C(LogoProc* p) {
    if (1140.0f <= (f32)++p->time || (lbl_804CB5B8->v48() & 0xFFF0)) {
        p->time = 0;
        fn_80083B78(p);
    } else if (300.0f <= (f32)++p->pageTime) {
        p->nextPage = p->page == 0;
        p->fadeLeft = p->fadeLen;
        p->pageTime = 0;
    }
}

void fn_80175D20(LogoProc* p) {
    p->page = 2;
    p->nextPage = 2;
    p->pageTime = 60;
}

/* second part: 14 seconds or until a button is pressed */
void fn_80175D38(LogoProc* p) {
    if (840.00006f <= (f32)++p->time || (lbl_804CB5B8->v48() & 0xFFF0)) {
        p->time = 0;
        fn_80083B78(p);
    }
}

/* the wait: ends when there is no process with the script of the logos any more */
void fn_80175DC0(Proc* p) {
    if (!fn_80083B84(lbl_80387928)) {
        fn_80083B78(p);
    }
}

/* starts the logos; `parent` waits for them */
void fn_80175E04(void* parent) {
    fn_80081194(lbl_803879D4, parent);
    fn_80081050(lbl_80387928, (void*)6);
}

/* Static initialiser (.ctors): the two waits of the script, 60 frames each. The compiler did not take their value for a
 * constant, so the original probably computes it from seconds. The words of a script are 32 bits wide. */
void fn_80175E40(void) {
    ((u32*)lbl_80387928)[15] = 0x003C100A;
    ((u32*)lbl_80387928)[30] = 0x003C100A;
}

}
