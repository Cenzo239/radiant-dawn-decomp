#include "game/rF_8017F400/u_8019FF0C.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036CA00) */

extern "C" {

/* Scaffolding, not game code: the pool offsets of the strings the TU's earlier functions use. */
#pragma push
#pragma force_active off
void StringPool_801A1A80(const char** p) {
    p[0] = "%s";
    p[1] = "%d";
    p[2] = "MP_WGT";
    p[3] = "MP_RNG";
    p[4] = "IID_GODDESSROD";
    p[5] = "MP_RNG_ALL";
    p[6] = " %d";
    p[7] = "%d\x81|%d";
    p[8] = "%d\x81|%s";
    p[9] = "MP_MPOW_HF";
    p[10] = "MP_POW";
    p[11] = "MP_HIT";
    p[12] = "MP_CRIT";
    p[13] = "MD_IMPOSSIBLE";
    p[14] = "window/help/help";
    p[15] = ".cms";
    p[16] = "SFX_SYS_HELP_WINDOW_OPEN1";
}
#pragma pop

/* help window process (class lbl_80388A70) */
typedef struct HelpProc {
    u8 pad[0x2E];
    u8 busy; /* 0x2e */
} HelpProc;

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

extern Pad* lbl_804CB5B8;
extern void fn_80006A2C(void* handle); /* release resource handle */
extern void fn_800068A0(void* handle, const char* path);
extern void* memset(void* p, int c, u32 n);
extern void* fn_80083B84(void* cls);
extern void* fn_80081050(void* cls, void* parent);
extern void* fn_80081194(void* cls, void* parent);
extern void fn_80083B78(void* proc);
extern void fn_80253EE4(f32 vol, const char* name); /* play SFX */
extern int fn_800CA3DC(const char* s, int n, f32 scale);
extern char* fn_800D0864(const char* id);
extern void fn_801C6EAC(const char* a, const char* b, char* out);

void fn_801A1A80(void)
{
    fn_80006A2C(&lbl_8041EB20.res);
    memset(&lbl_8041EB20, 0, sizeof(HelpWin));
}

static inline BOOL Help_IsIdle(void)
{
    HelpProc* p = (HelpProc*)fn_80083B84(lbl_80388A70);
    if (p == NULL) {
        return FALSE;
    }
    return p->busy == 0;
}

void fn_801A1CFC(HelpWin* h)
{
    if (Help_IsIdle() && !(h->flags & 1)) {
        h->flags |= 1;
        h->winFromX = h->winX;
        h->winFromY = h->winY;
        h->winToX = 24.0f + h->x;
        h->winToY = 25.0f + h->y;
        h->fromW = h->w;
        h->fromH = h->h;
        h->toW = 0.0f;
        h->toH = 0.0f;
        h->time = 8;
        fn_80253EE4(0.0f, "SFX_SYS_HELP_WINDOW_CLOSE1");
    }
}

BOOL fn_801A2224(void)
{
    return Help_IsIdle();
}

void fn_801A2384(void* p)
{
    if (lbl_804CB5B8->getHeld() & 0xF0FFFF) {
        fn_801A1CFC(&lbl_8041EB20);
        fn_80083B78(p);
    }
}

void fn_801A23E0(int x, int y, const char* id, void* parent)
{
    char path[0x60];
    char* msg;
    fn_80081194(lbl_80388A90, parent);
    msg = fn_800D0864(id);
    if (!Help_IsIdle()) {
        fn_80081050(lbl_80388A70, parent);
        memset(&lbl_8041EB20, 0, sizeof(HelpWin));
        lbl_8041EB20.x = x;
        lbl_8041EB20.y = y;
        lbl_8041EB20.winX = x;
        lbl_8041EB20.winY = y;
        lbl_8041EB20.w = 0.0f;
        lbl_8041EB20.h = 0.0f;
        fn_801C6EAC("window/help/help", ".cms", path);
        fn_800068A0(&lbl_8041EB20.res, path);
        fn_80253EE4(0.0f, "SFX_SYS_HELP_WINDOW_OPEN1");
        fn_801A1DCC(&lbl_8041EB20, msg, x, y);
    }
    lbl_8041EB20.kind = 1;
    lbl_8041EB20.flags |= 2;
}

}
