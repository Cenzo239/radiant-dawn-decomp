/* Second-hand shop screen: the steps of its process script (lbl_8038E1D0) that use a string of the screen, and
   fn_8020540C, with which the tab strip of the item list moves left and right (at either end it goes round; the same
   function as fn_801FFE90, fn_80211D2C and fn_80212070).
   The steps without strings are in fn_80200E50.cpp. That file also feeds other link units, and the string pool
   (sshop_str.h) belongs to this one only. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/sshop_str.h"
#pragma auto_inline off

extern "C" {
extern VO0N* lbl_804CB5B8; /* the pad: v3C repeated, v48 pressed buttons */
extern char lbl_8041EB20[]; /* the item window */
void* fn_801E5640(void*, int, int);
void fn_801E5734(void*, void*);
void fn_801E495C(void*, void*, void*, int);
int fn_801A2224(void*);
void fn_8020291C(void*);
void fn_80083DC4(void*, int);
void fn_80083B78(void*);
void fn_80253EE4(const char*, f32);
#if TARGET_PC
FE10_PROTO void fn_8014C2AC(p32arg);
#else
void fn_8014C2AC(int);
#endif
typedef struct K { u8 pad[8]; s16 x8, xa; u8 pad_c[0x24 - 0xc]; u8 x24; } K;
K* fn_801E041C(const char*, const char*);
void fn_800D5448(void*, void*, int);
typedef struct Pt { s16 x, y; } Pt;
typedef struct LMH { u8 pad[0x64]; const char* x64; } LMH;
typedef struct Msg { u8 pad[0x18]; int x18; u8 pad1c[0x2c - 0x1c]; const char* x2c; } Msg;
typedef struct Sc { u8 pad[0x40]; void* x40; u8 pad44[4]; Msg* x48; } Sc;
typedef struct LW { void* vt; int rc; s16 x8; s16 xa, xc; } LW;

/* asks whether to sell: the menu with the two answers */
void fn_80203838(Sc* o) {
    K* w = fn_801E041C("MMM_SELL", "MMM_DENIAL");
    w->x8 = 0x180;
    w->xa = 0x1b;
    w->x24 = 1;
    fn_800D5448(w, o, 0);
    {
        const char* s = o->x48->x2c;
        LMH* p = (LMH*)fn_801E5640(o, -0x1000, 0);
        if (p != NULL) {
            p->x64 = s;
        }
    }
}

void fn_80203F80(Sc* o) {
    LW* w = (LW*)fn_801E5640(o, 1, 0);
    if (inputBlocked()) {
        return;
    }
    if ((lbl_804CB5B8->v48() & 0x1c00) && !fn_801A2224(lbl_8041EB20)) {
        s16 y = w->xc;
        Pt p;
        p.x = 0x12c;
        p.y = y;
        fn_801E495C(o, w, &p, 0);
        fn_8020291C(o);
        fn_80083DC4(o, 5);
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
    }
}

void fn_80204064(Sc* o) {
    fn_801E5734(o, fn_801E5640(o, -0x1000, 0));
    if (inputBlocked()) {
        return;
    }
    if (lbl_804CB5B8->v48() & 0xc00) {
        fn_801E5734(o, o->x40);
        fn_8014C2AC(o->x48->x18);
        fn_80253EE4("SFX_SYS_MSG_OK1", 0.0f);
        fn_80083B78(o);
    }
}

void fn_80204174(void* o) {
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xc00)) {
        fn_80253EE4("SFX_SYS_MSG_OK1", 0.0f);
        fn_80083B78(o);
    }
}

#if !TARGET_PC
/* The end of the unit's .data (0x8038E720-0x8038E758): the messages of two inline allocators, the one of the item list
   (fn_801ED010) and the one of the vector in fn_80204A08. No code uses them: those two functions name the strings of
   earlier units (lbl_8038D1E0 and lbl_80387C78), which the linker kept for all copies of the same allocator. These stayed
   because fn_80204348 refers to the section as a whole. */
char lbl_8038E720[] = "Memory allocation failure";
char lbl_8038E73C[] = "Memory allocation failure";
#endif

class T; /* the item list; its member function picks the category */
typedef void (T::*PFn)(void*, int, int);
typedef struct Bp { u8 pad[0x3c]; T* x3c; int x40; PFn x44; } Bp;
void fn_8020540C(Bp* o, void* a) {
    u32 k;
    int cur;
    int n;
    if (inputBlocked()) {
        return;
    }
    k = lbl_804CB5B8->v3C();
    lbl_804CB5B8->v48();
    cur = o->x40;
    if (k & 0x100001) {
        n = cur - 1;
        if (cur == 0) {
            n = 7;
        }
        if (cur != n) {
            if (o->x3c != NULL && o->x44 != NULL) {
                (o->x3c->*o->x44)(a, n, 1);
            }
            fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE2", 0.0f);
        }
    } else if (k & 0x200002) {
        n = cur + 1;
        if (cur == 7) {
            n = 0;
        }
        if (cur != n) {
            if (o->x3c != NULL && o->x44 != NULL) {
                (o->x3c->*o->x44)(a, n, 2);
            }
            fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE2", 0.0f);
        }
    }
}
}
