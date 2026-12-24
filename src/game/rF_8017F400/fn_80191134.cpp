/* Config menu: end of the screen, start of its process, and what other code asks about it. */
#include "game/rF_8017F400/types.h"

#pragma auto_inline off
#pragma readonly_strings on /* the name of the process is .rodata (lbl_8036C098) */

extern "C" {

/* C++ object whose vptr sits at +0x28 (after its data members) */
class Obj28 {
public:
    u8 data[0x28];
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void release(int flag); /* vtable +0x14 */
};

typedef struct Struct80191134 {
    u8 pad[0x30];
    void* res;     /* 0x30 */
    u8 flags34;    /* 0x34 */
    u8 pad35[0x60 - 0x35];
    Obj28* obj;    /* 0x60 */
    u8 pad64[0x76 - 0x64];
    u8 closed;     /* 0x76 */
    u8 pad77;
    void* proc;    /* 0x78 */
} Struct80191134;

typedef struct CursorProc {
    u8 pad[0x58];
    int x;        /* 0x58 */
    int y;        /* 0x5C */
    u8 pad60[0xA];
    s8 dir;       /* 0x6A */
} CursorProc;

extern void fn_8018ED90(Struct80191134* p);
extern void fn_80081A90(void* proc);
extern void fn_80006A2C(void* handle);
extern void* fn_80081194(void* cls, void* parent);
extern void* fn_80083B84(void* cls);

void fn_80191134(Struct80191134* p)
{
    if (!p->closed) {
        if (p->obj != NULL) {
            p->obj->release(1);
        }
        fn_8018ED90(p);
        fn_80081A90(p->proc);
        if (p->res != NULL) {
            fn_80006A2C(&p->res);
        }
        p->closed = 1;
    }
}

void fn_801911B4(Struct80191134* p)
{
    p->flags34 |= 1;
}

void fn_801911C4(Struct80191134* p)
{
    p->flags34 &= ~1;
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_803884A0[];
#else
extern int fn_800C7FA0(void);           /* is the screen faded out? */
extern void fn_80068C58(void);          /* volume of sound channel 2 down: the map is hidden */
extern void fn_80068C08(void);          /* and up again */
extern void fn_80185720(void);          /* hides the windows over the map */
extern void fn_801856C8(void);          /* shows them again */
extern void fn_8018F19C(void* p);
extern void fn_8018F394(void* p);
extern void fn_801BA354(void* parent);  /* list of the units, for their battle animations */
extern void fn_8008D058(void* parent);  /* adjustment of the screen */

/* Script of the screen's process. The lower half of a command word is its opcode, the upper half its argument:
 *   0x2003 name of the process          0x2004 callback at its end
 *   0x200F call                         0x201A call every frame, until fn_80083DC4 jumps
 *   0x1001 label                        0x100C goto
 *   0x2010 goto if the call returns nonzero
 *   0x100A wait n frames (0: one)       0x1104 wait for the end of the screen fade
 *   0x2102 screen fade (kind: 2 in, 3 out; milliseconds)
 *   0      end */
void* lbl_803884A0[] = {
    (void*)0x2003, (void*)"E_ConfigMode",
    (void*)0x100A,
    (void*)0x00632010, (void*)fn_800C7FA0,
    (void*)0x00032102, (void*)200,
    (void*)0x1104,
    (void*)0x00631001,                 /* 99: the screen is dark */
    (void*)0x200F, (void*)fn_80068C58,
    (void*)0x200F, (void*)fn_80185720,
    (void*)0x200F, (void*)fn_8018F19C, /* sets the screen up */
    (void*)0x2004, (void*)fn_80191134, /* writes the options back and frees it */
    (void*)0x00022102, (void*)200,
    (void*)0x1104,
    (void*)0x1001,                     /* 0: the list of the options */
    (void*)0x201A, (void*)fn_8018F394, /* its keys (fn_8018F4F4), which jump to 1, 2 and 3 */
    (void*)0x0003100C,
    (void*)0x00011001,                 /* 1: the battle animations of each unit */
    (void*)0x00032102, (void*)200,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801911B4, /* stops drawing the list */
    (void*)0x200F, (void*)fn_801BA354,
    (void*)0x200F, (void*)fn_801911C4, /* draws it again */
    (void*)0x00022102, (void*)200,
    (void*)0x1104,
    (void*)0x100C,
    (void*)0x00021001,                 /* 2: the adjustment of the screen */
    (void*)0x00032102, (void*)200,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801911B4,
    (void*)0x200F, (void*)fn_8008D058,
    (void*)0x200F, (void*)fn_801911C4,
    (void*)0x00022102, (void*)200,
    (void*)0x100C,
    (void*)0x00031001,                 /* 3: back to the map */
    (void*)0x00032102, (void*)200,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80191134,
    (void*)0x200F, (void*)fn_801856C8,
    (void*)0x200F, (void*)fn_80068C08,
    (void*)0x00022102, (void*)200,
    0,
};
#endif

void fn_801911D4(void* parent)
{
    CursorProc* c = (CursorProc*)fn_80081194(lbl_803884A0, parent);
    c->y = -1;
    c->x = -1;
}

static inline BOOL Cursor_Exists(void)
{
    return fn_80083B84(lbl_803884A0) != NULL;
}

BOOL fn_8019120C(void)
{
    return Cursor_Exists();
}

BOOL fn_80191240(s16* x, s16* y, int* dir)
{
    *x = -1;
    *y = -1;
    if (!Cursor_Exists()) {
        return FALSE;
    }
    CursorProc* c = (CursorProc*)fn_80083B84(lbl_803884A0);
    *x = c->x;
    *y = c->y;
    *dir = c->dir;
    return TRUE;
}

}
