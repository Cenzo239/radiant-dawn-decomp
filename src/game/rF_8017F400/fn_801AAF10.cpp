/* The movie room: setup, keys, the player around a movie, the process script and the function that opens the room. */
#include "game/rF_8017F400/u_801AA1B4.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D4B8) */

extern "C" {

class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38();
    virtual u32 rep();  /* +0x3C */
    virtual void v40(); virtual void v44();
    virtual u32 held(); /* +0x48 */
};

extern Pad* lbl_804CB5B8;
extern char lbl_804CA798[8];
extern void fn_801AA1CC(void);
extern void fn_801C6EAC(const char* a, const char* b, char* out);
extern void fn_800068A0(void* res, const char* path);
extern void* fn_80078CCC(u32 size, const char* tag, int arg);
extern void* fn_80179660(void* p);
extern void fn_801798A8(void* w, int a);
extern void fn_8017980C(void* w, int x, int y, int z);
extern void fn_80253EE4(const char* s, f32 v);
extern void fn_80083DC4(void* p, int r);
extern void fn_80083B78(void* p);
extern double fn_80295CF0(double x);
extern void fn_80006A2C(void* p);
extern void fn_80078E24(void* p);
extern void fn_800D1D14(const char* file, int b, int c);
extern int fn_800D2150(void);
extern void* fn_80081194(void* script, void* parent);
extern void fn_800D20A4(void); /* fades out the sound of the movie in 100 ms */
extern void fn_800D20B0(void); /* ends the movie */

void fn_801AAF10(void) {
    char path[0x60];
    int z = 0;
    int i;
    lbl_804CB98C->flags = z;
    lbl_804CB98C->sel = z;
    lbl_804CB98C->x = -100;
    lbl_804CB98C->y = -100;
    lbl_804CB98C->listX = 0x68;
    lbl_804CB98C->listY = 0x70;
    lbl_804CB98C->scrollTo = z;
    lbl_804CB98C->scrollFrom = z;
    lbl_804CB98C->scroll = z;
    lbl_804CB98C->scrollTime = z;
    for (i = 0; i < 11; i++) {
        MoviePos* p = &lbl_804CB98C->pos[i];
        p->x = lbl_804CB98C->listX + 0x16;
        p->y = lbl_804CB98C->listY + 10 + i * 30;
    }
    lbl_804CB98C->moveTime = 4;
    lbl_804CB98C->fromX = lbl_804CB98C->x;
    lbl_804CB98C->fromY = lbl_804CB98C->y;
    lbl_804CB98C->toX = lbl_804CB98C->pos[lbl_804CB98C->sel].x;
    lbl_804CB98C->toY = lbl_804CB98C->pos[lbl_804CB98C->sel].y - lbl_804CB98C->scrollTo * 30;
    lbl_804CB98C->moveTime = 0;
    lbl_804CB98C->x = lbl_804CB98C->toX;
    lbl_804CB98C->y = lbl_804CB98C->toY;
    fn_801C6EAC("window/movieroom/movieroom", ".cms", path);
    fn_800068A0(&lbl_804CB98C->arch, path);
    {
        void* p = fn_80078CCC(0x2C, lbl_804CA798, 0);
        if (p != NULL) {
            p = fn_80179660(p);
        }
        lbl_804CB98C->bar = (MovieBar*)p;
    }
    fn_801798A8(lbl_804CB98C->bar, 1);
    fn_8017980C(lbl_804CB98C->bar, lbl_804CB98C->listX + 0xEE, lbl_804CB98C->listY + 0xA, 0xEC);
}

static inline void ScrollToI(int from, int to, int n) {
    lbl_804CB98C->scrollFrom = from;
    lbl_804CB98C->scrollTo = to;
    lbl_804CB98C->scrollLength = n;
    lbl_804CB98C->scrollTime = n;
}

static inline void ScrollTo(f32 from, f32 to, int n) {
    lbl_804CB98C->scrollFrom = from;
    lbl_804CB98C->scrollTo = to;
    lbl_804CB98C->scrollLength = n;
    lbl_804CB98C->scrollTime = n;
}

void fn_801AB1C4(void) {
    u32 held = lbl_804CB5B8->held();
    u32 rep = lbl_804CB5B8->rep();
    int sel = lbl_804CB98C->sel;
    if (held & 0x400) {
        fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
        fn_80083DC4(lbl_804CB988, 1);
        return;
    }
    if (held & 0x800) {
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        fn_80083B78(lbl_804CB988);
        return;
    }
    if (sel == 0) {
        if (held & 0x800008) {
            lbl_804CB98C->sel = 10;
            ScrollToI(lbl_804CB98C->scroll, 3, fn_80295CF0(44.0));
        }
    } else if (rep & 0x800008) {
        lbl_804CB98C->sel = sel - 1;
        if (lbl_804CB98C->sel - lbl_804CB98C->scroll <= 1.0f && lbl_804CB98C->scroll > 0.0f) {
            ScrollTo(lbl_804CB98C->scroll, lbl_804CB98C->scroll - 1.0f, 4);
        }
    }
    if (lbl_804CB98C->sel == 10) {
        if (held & 0x400004) {
            lbl_804CB98C->sel = 0;
            ScrollToI(lbl_804CB98C->scroll, 0, fn_80295CF0(44.0));
        }
    } else if (rep & 0x400004) {
        lbl_804CB98C->sel = lbl_804CB98C->sel + 1;
        if (lbl_804CB98C->sel - lbl_804CB98C->scroll >= 6.0f && lbl_804CB98C->scroll < 3.0f) {
            ScrollTo(lbl_804CB98C->scroll, 1.0f + lbl_804CB98C->scroll, 4);
        }
    }
    if (sel != lbl_804CB98C->sel) {
        lbl_804CB98C->moveTime = 4;
        lbl_804CB98C->fromX = lbl_804CB98C->x;
        lbl_804CB98C->fromY = lbl_804CB98C->y;
        lbl_804CB98C->toX = lbl_804CB98C->pos[lbl_804CB98C->sel].x;
        lbl_804CB98C->toY = lbl_804CB98C->pos[lbl_804CB98C->sel].y - lbl_804CB98C->scrollTo * 30;
        fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE1", 0.0f);
    }
}

void fn_801AB50C(void) {
    fn_80006A2C(&lbl_804CB98C->arch);
    if (lbl_804CB98C->bar != NULL) {
        lbl_804CB98C->bar->destroy(1);
    }
    fn_80078E24(lbl_804CB988->room);
    lbl_804CB988->room = NULL;
    lbl_804CB98C = NULL;
}

void fn_801AB574(void) {
    lbl_804CB98C->flags |= 1;
}

void fn_801AB588(void) {
    fn_800D1D14(lbl_80389010[lbl_804CB98C->sel].file, 0, 1);
}

void fn_801AB5AC(void) {
    u32 held = lbl_804CB5B8->held();
    if (fn_800D2150() == 0 || (held & 0x4000)) {
        fn_80083B78(lbl_804CB988);
    }
}

void fn_801AB604(void) {
    lbl_804CB98C->flags &= ~1;
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80389098[];
#else
#pragma push
#pragma pool_strings off /* the name of the process is an object of its own, in front of the pool */

/* The process (format: rJ_800799AC/NOTES.md). The lower half of a command word is its opcode, the upper half its
 * argument:
 *   0x2003 name of the process          0x2004 call when the process ends
 *   0x200F call                         0x2005 call every frame, after the script
 *   0x1001 label                        0x201A call every frame, until fn_80083B78 or a jump (fn_80083DC4)
 *   0x100C goto                         0x100A wait one frame
 *   0x2102 screen fade (kind: 2 in, 3 out; milliseconds)
 *   0x1104 wait for the end of the fade 0      end */
void* lbl_80389098[] = {
    (void*)0x2003, (void*)"E_MovieRoom",
    (void*)0x2004, (void*)fn_801AB50C, /* frees the room */
    (void*)0x100A,
    (void*)0x00032102, (void*)100,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801AAF10, /* sets the room up */
    (void*)0x2005, (void*)fn_801AA1CC, /* draws it */
    (void*)0x1001,                     /* 0: the list */
    (void*)0x00022102, (void*)250,
    (void*)0x201A, (void*)fn_801AB1C4, /* its keys: on to 1, or out of the room */
    (void*)0x1104,
    (void*)0x00032102, (void*)250,
    (void*)0x1104,
    (void*)0x0002100C,
    (void*)0x00011001,                 /* 1: the chosen movie */
    (void*)0x00032102, (void*)250,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801AB574, /* hides the room */
    (void*)0x00022102, (void*)10,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801AB588, /* starts the movie */
    (void*)0x201A, (void*)fn_801AB5AC, /* until it is over, or a key */
    (void*)0x200F, (void*)fn_800D20A4,
    (void*)0x00032102, (void*)100,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_800D20B0,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801AB604, /* shows the room again */
    (void*)0x100C,
    (void*)0x00021001,                 /* 2: the end */
    0,
};
#pragma pop
#endif

void fn_801AB618(void* parent) {
    lbl_804CB988 = (MovieProc*)fn_80081194(lbl_80389098, parent);
    lbl_804CB988->room = (MovieRoom*)fn_80078CCC(0xD4, "", 0);
    lbl_804CB98C = lbl_804CB988->room;
}

}
