#include "game/rF_8017F400/u_8019FF0C.h"
#pragma auto_inline off
extern "C" {
extern const char* fn_800D0864(const char*);
extern const char* fn_8010F628(void*);
struct Sys { u8 pad[0x1BC8]; s8 lang; };
extern Sys* fn_8024BC94(void);
struct U4 { u8 p[4]; u32 x4; };
extern U4* fn_801116B8(HelpItem*);

void fn_801A1DCC(HelpWin* p, const char* s, f32 x, f32 y) {
    f32 xx, yy, w, h;
    if (p->flags & 1) return;
    p->fromX = p->x;
    p->fromY = p->y;
    p->toX = x;
    p->toY = y;
    p->item = 0;
    if (s) fn_801A2268(p, fn_800D0864(s));
    else p->line[0][0] = 0;
    w = (f32)(p->maxw + 0x1E);
    h = 24.0f * (f32)p->nlines + 38.0f;
    if (w < 112.0f) w = 112.0f;
    if (h < 57.0f) h = 57.0f;
    xx = (16.0f + x) - 0.5f * w;
    yy = 50.0f + y;
    if (xx < 32.0f) xx = 16.0f;
    if (xx + w > 592.0f) xx = 592.0f - w;
    if (yy + h > 450.0f) yy = yy - 40.0f - h;
    p->winFromX = p->winX;
    p->winFromY = p->winY;
    p->winToX = xx;
    p->winToY = yy;
    p->fromW = p->w;
    p->fromH = p->h;
    p->toW = w;
    p->toH = h;
    p->time = 8;
}
static inline u8 EType(HelpItem* e) { if (e->d) return e->d->kind; return 0x13; }
void fn_801A1F64(HelpWin* p, HelpItem* e, f32 x, f32 y) {
    f32 lim[2];
    f32 xx, yy, w, h;
    if (p->flags & 1) return;
    p->fromX = p->x;
    p->fromY = p->y;
    p->toX = x;
    p->toY = y;
    p->item = e;
    fn_801A2268(p, fn_800D0864(fn_8010F628(e->d)));
    if (fn_8024BC94()->lang == 0) { lim[0] = 270.0f; lim[1] = 500.0f; }
    else { lim[0] = 313.0f; lim[1] = 520.0f; }
    if (EType(e) == 0xB && (fn_801116B8(e)->x4 & 0x10)) {
        if ((f32)p->maxw < lim[0]) p->maxw = (int)lim[0];
        p->nlines++;
    } else if (EType(e) != 0xF && EType(e) != 0xE) {
        if ((f32)p->maxw < lim[1]) p->maxw = (int)lim[1];
        p->nlines++;
    }
    w = (f32)(p->maxw + 0x1E);
    if (w < 112.0f) w = 112.0f;
    h = 24.0f * (f32)p->nlines + 38.0f;
    if (h < 57.0f) h = 57.0f;
    xx = (16.0f + x) - 0.5f * w;
    yy = 50.0f + y;
    if (xx < 32.0f) xx = 32.0f;
    if (xx + w > 592.0f) xx = 592.0f - w;
    if (yy + h > 450.0f) yy = yy - 40.0f - h;
    p->winFromX = p->winX;
    p->winFromY = p->winY;
    p->winToX = xx;
    p->winToY = yy;
    p->fromW = p->w;
    p->fromH = p->h;
    p->toW = w;
    p->toH = h;
    p->time = 8;
}
}
