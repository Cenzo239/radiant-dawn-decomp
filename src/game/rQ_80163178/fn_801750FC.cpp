/* Small methods of the menu classes, 0x801750FC..0x80175294. In the original they are inline functions of the header with
 * the classes: the compiler puts them at the end of a file that includes it, here that of the process "E_CP_Versus"
 * (fn_80172E6C.cpp). The vtables that hold them are in other files (rI_801DD7D4/fn_801DF530.cpp). The slots are those of
 * rK_800CF8BC/menu.h and rA_800068A0/menu_vt.h; the other names are guesses. */
#include "game/rQ_80163178/base.h"

/* An entry of a menu, for the methods 0x68 and 0x74 of the labels of a prompt (vtable lbl_8038C3D0) */
struct PromptLabel {
    u8 pad0[8];
    int value; /* 0x8 */
    u8 padC;
    u8 flags;  /* 0xD */
};

struct MenuBase {
    int x0;
};

/* A menu with a frame (vtables lbl_8038C8A8, lbl_8038C2F8); its virtual functions are named after their slots */
class FrameMenu : public MenuBase {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual s16 v48(); /* x of the entries */
    virtual void v4C();
    virtual s16 v50(); /* width */
    virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68();
    virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80();
    virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94(); virtual void v98();
    virtual void v9C(); virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC(); virtual void vB0();
    virtual void vB4(); virtual void vB8(); virtual void vBC(); virtual void vC0(); virtual void vC4(); virtual void vC8();
    virtual int vCC(); /* height of a line of a prompt */

    s16 x;        /* 0x08 */
    s16 y;        /* 0x0A */
    s16 width;    /* 0x0C */
    s16 height;   /* 0x0E */
    s16 entryX;   /* 0x10 */
    s16 entryY;   /* 0x12 */
    s16 h14;      /* 0x14 */
    s16 h16;      /* 0x16 */
    f32 z;        /* 0x18 */
    u8 pad1C[2];
    s16 openTime; /* 0x1E: frames that it takes to open and to close */
    u8 pad20[5];
    u8 b25;       /* 0x25 */
    u8 flags;     /* 0x26 */
};

/* The process that shows a menu */
struct MenuProc {
    u8 pad0[0xA4];
    s8 count; /* 0xA4: number of entries */
};

extern "C" {

#if TARGET_PC
FE10_PROTO void fn_80079210(void *);
#else
void fn_80079210(void* p); /* operator delete */
#endif

void fn_801750FC(PromptLabel* l, int value) { /* 0x74 */
    l->value = value;
}

void fn_80175104(PromptLabel* l, int flags) { /* 0x68 */
    l->flags |= flags;
}

/* 0x90: destructor of a prompt */
FrameMenu* fn_80175114(FrameMenu* m, int del) {
    if (m != 0 && del > 0) {
        fn_80079210(m);
    }
    return m;
}

s16 fn_80175154(FrameMenu* m) { return m->width; }    /* 0x50 */
s16 fn_8017515C(FrameMenu* m) { return m->height; }   /* 0x54 */
s16 fn_80175164(FrameMenu* m) { return m->openTime; } /* 0x6C: frames to close */
s16 fn_8017516C(FrameMenu* m) { return m->openTime; } /* 0x68: frames to open */
int fn_80175174(void) { return 1; }                   /* 0xA4 */

/* 0xA0 */
int fn_8017517C(FrameMenu* m, MenuProc* p) {
    return p->count;
}

f32 fn_80175188(FrameMenu* m) { return m->z; }      /* 0x70 */
s16 fn_80175190(FrameMenu* m) { return m->h16; }    /* 0x9C */
s16 fn_80175198(FrameMenu* m) { return m->h14; }    /* 0x98 */
s16 fn_801751A0(FrameMenu* m) { return m->entryY; } /* 0x4C */
s16 fn_801751A8(FrameMenu* m) { return m->entryX; } /* 0x48 */
s16 fn_801751B0(FrameMenu* m) { return m->y; }      /* 0x64 */
s16 fn_801751B8(FrameMenu* m) { return m->x; }      /* 0x60 */

/* 0x5C of a prompt: height of an entry */
int fn_801751C0(FrameMenu* m) {
    return m->vCC();
}

int fn_801751D0(void) { return 28; } /* 0xCC */

/* 0x58 of a prompt: width of an entry, a third of the room between the margins */
s16 fn_801751D8(FrameMenu* m) {
    s16 width = m->v50();
    s16 room = width - m->v48() * 2;
    return room / 3;
}

int fn_80175258(FrameMenu* m, int flags) { return m->flags & flags; }  /* 0xC0 */
void fn_80175264(FrameMenu* m, int flags) { m->flags &= ~flags; }      /* 0xBC */
void fn_80175274(FrameMenu* m, int flags) { m->flags |= flags; }       /* 0xB8 */
u8 fn_80175284(FrameMenu* m) { return m->b25; }                        /* 0xB4 */
void fn_8017528C(FrameMenu* m, s8 v) { m->b25 = v; }                   /* 0xB0 */

}
