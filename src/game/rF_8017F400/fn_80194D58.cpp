/* File menu: choice cursor input (three choices). */
#include "game/rF_8017F400/u_801945C0.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036C5E8) */

extern "C" {

/* menu/help-bar global, pointed to by lbl_804CB934 */
typedef struct HelpBar {
    u32 flags;      /* 0x0 */
    u8 pad4[0x1C - 0x4];
    int mode;       /* 0x1c */
    char text[0x6C]; /* 0x20 */
    u8 x8c;
    u8 x8d;
    u8 x8e;
    u8 pad8f;
    s16 x90;
    u8 pad92[2];
    int x94;
    int x98;
    u8 pad9c[0x488 - 0x9C];
    struct FMCursor {
        s16 x0;
        s16 x2;   /* 0x48a */
        s16 x4;   /* 0x48c */
        s16 x6;   /* 0x48e */
        s16 x8;   /* 0x490 */
        s16 xa;   /* 0x492 */
        s16 xc;   /* 0x494 */
        s16 xe;   /* 0x496 */
        s16 x10;  /* 0x498 */
        s16 x12;  /* 0x49a */
        s16 x14;  /* 0x49c */
        s16 x16;  /* 0x49e */
        s16 x18;  /* 0x4a0 */
        s16 sel;  /* 0x4a2 */
        f32 alpha; /* 0x4a4 */
        void* win[2]; /* 0x4a8 */
    } cur; /* 0x488 */
} HelpBar;

typedef struct SysInfo {
    u8 pad[0x20];
    u32 flags; /* 0x20 */
} SysInfo;

class Pad {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual u32 getTrigger(); /* vtable +0x34 */
    virtual void v38();
    virtual u32 getRepeat();  /* vtable +0x3c */
    virtual void v40();
    virtual void v44();
    virtual u32 getHeld();    /* vtable +0x48 */
};

extern HelpBar* lbl_804CB934;
extern void fn_80083B78(void* proc);
extern SysInfo* fn_8024BC94(void);
extern Pad* lbl_804CB5B8;
extern s16 lbl_804CB93A;
extern void fn_80253EE4(f32 vol, const char* name); /* play SFX */

static inline void FM_MoveRect(HelpBar::FMCursor* c, s16 x, s16 y, s16 w, s16 h)
{
    c->xe = c->xa;
    c->x10 = c->xc;
    c->x12 = x;
    c->x14 = y;
    c->x18 = h;
    c->x16 = w;
}
static inline void FM_SetBarColor(u8 c, int t)
{
    HelpBar* g = lbl_804CB934;
    g->x8d = g->x8c;
    g->x8e = c;
    g->x98 = t;
    g->x94 = t;
}
static inline void FM_Hide(void)
{
    HelpBar::FMCursor* c = &lbl_804CB934->cur;
    c->x2 = 4;
    c->x4 = 5;
    c->xa = -1000;
    c->xc = -1000;
}
#define CUR (&lbl_804CB934->cur)
void fn_80194D58(void* proc) {
    u32 trig = lbl_804CB5B8->getHeld();
    u32 rep = lbl_804CB5B8->getRepeat();
    SysInfo* sys = fn_8024BC94();
    if (trig & 0x400) {
        if (lbl_804CB934->cur.sel == 2 && !(sys->flags & 4)) {
            fn_80253EE4(0.0f, "SFX_SYS_MISS1");
        } else {
            fn_80253EE4(0.0f, "SFX_SYS_SELECT1");
            FM_SetBarColor(0, 15);
            FM_Hide();
            lbl_804CB93A = lbl_804CB934->cur.sel;
            fn_80083B78(proc);
        }
    } else if (trig & 0x800) {
        fn_80253EE4(0.0f, "SFX_SYS_CANCEL1");
        FM_SetBarColor(0, 15);
        FM_Hide();
        lbl_804CB93A = 3;
        fn_80083B78(proc);
    } else {
        HelpBar* g = lbl_804CB934;
        s16 old = g->cur.sel;
        if ((rep & 0x200002) || (trig & 0x200002)) {
            g->cur.sel++;
            FM_MoveRect(&g->cur, (g->cur.x6 + 0x55) + g->cur.sel * 0x73, g->cur.x8 + 0x5C, 4, 4);
            {
                HelpBar::FMCursor* hc = &lbl_804CB934->cur;
                if (hc->sel > 2) {
                    if (trig & 0x200002) { hc->sel = 0; FM_MoveRect(hc, hc->x6 + 0x55, hc->x8 + 0x5C, 4, 4); }
                    else { hc->sel = 2; FM_MoveRect(hc, hc->x6 + 0x13b, hc->x8 + 0x5C, 4, 4); }
                }
            }
        }
        if ((rep & 0x100001) || (trig & 0x100001)) {
            HelpBar* g = lbl_804CB934;
            g->cur.sel--;
            FM_MoveRect(&g->cur, (g->cur.x6 + 0x55) + g->cur.sel * 0x73, g->cur.x8 + 0x5C, 4, 4);
            {
                HelpBar::FMCursor* hc = &lbl_804CB934->cur;
                if (hc->sel < 0) {
                    if (trig & 0x100001) { hc->sel = 2; FM_MoveRect(hc, hc->x6 + 0x13b, hc->x8 + 0x5C, 4, 4); }
                    else { hc->sel = 0; FM_MoveRect(hc, hc->x6 + 0x55, hc->x8 + 0x5C, 4, 4); }
                }
            }
        }
        if (old != lbl_804CB934->cur.sel) fn_80253EE4(0.0f, "SFX_SYS_CURSOR_WINDOW_MOVE1");
    }
}
}
