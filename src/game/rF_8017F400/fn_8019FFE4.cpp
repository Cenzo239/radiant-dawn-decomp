/* fn_8019FFE4 (0x1A9C): help window draw, with the item stat block (proposed name: DrawHelpWindow).
   What made it exact, from the 192-word draft:
   - the thirteen frame pieces are a static function (Piece), inlined everywhere, with the texture origin as a named
     local `f32 u = 0.0f;`. A plain `static`, not `static inline`: its literals (0.0f and the unsigned conversion
     constant) come before the class table's "E_Help" in .sdata2, so the original compiled it on its own as well;
   - x, y, xx and xc are s16, and the label texts are passed straight to Label() instead of through named locals;
   - xc is advanced through a reference (Adv), which keeps it one value in one register instead of separate webs;
   - one width variable per stat, declared after xc and before xx. */
#include "game/rF_8017F400/u_8019FF0C.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036CA00) */
extern "C" {
typedef struct TexH { u16 x0, x2; } TexH;
typedef struct TwoC { GXColor a, b; } TwoC;
typedef struct IInfo { u32 x0, x4; } IInfo;
extern void fn_80083B78(void*);
extern f32 fn_8017F68C(int, f32, f32, f32, f32);
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E7DC(int);
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E5C0(f32, f32, f32, f32, f32, f32, f32, f32);
extern void fn_8007E174(int, int);
extern void fn_8007E74C(void*, int);
extern void fn_8007E7B4(void);
extern void fn_800712E8(int, int, int);
extern u8* fn_800CD204(int);
extern void* fn_80006A0C(void*, int);
extern void fn_801BC88C(void* a, int b, GXColor c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern IInfo* fn_801116B8(HelpItem*);
extern const char* fn_8010FECC(int, int);
extern char* fn_800D0864(const char*);
extern void fn_800800D4(int);
extern void fn_80080330(f32, f32);
extern void fn_80080508(GXColor);
extern void fn_80080BB4(int, const GXColor*, f32);
extern void fn_80080C24(const char*);
extern void fn_80080308(void);
extern int fn_800CA3DC(const char*, int, f32);
extern void fn_800CB3A8(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
extern const char* fn_801113DC(int);
extern u8 fn_80110EB0(HelpItem*);
extern u8 fn_80110DA8(HelpItem*);
extern u8 fn_80110E00(HelpItem*);
extern u8 fn_80110E58(HelpItem*);
extern int fn_80290DDC(char*, const char*, ...);
extern int fn_80291188(const char*, const char*);
extern char* strcpy(char*, const char*);
extern u8 fn_801107B8(HelpItemData*, int);
extern u8 fn_801108F0(HelpItemData*);
extern u8 fn_801107A0(HelpItemData*, int);
extern u8 fn_801108D8(HelpItemData*);
static inline u8 Kind(HelpItemData* d) { return d ? d->kind : 0x13; }
static inline void Label(char* s, s16 x, s16 y) {
    GXColor a = { 0xff, 0xff, 0xff, 0xff };
    GXColor b = { 0x24, 0x24, 0x24, 0xff };
    fn_800800D4(5);
    fn_80080330(x, y);
    fn_80080508(a);
    fn_80080BB4(1, &b, 1.0f);
    fn_80080C24(s);
    fn_80080308();
}
#define TXT(X, Y, ...) fn_800CB3A8(1.0f, 0.0f, X, Y, 2, 0, 0, __VA_ARGS__)
#pragma push
#pragma force_active off /* every call is inlined: the linker drops the function itself */
static void Piece(HelpWin* e, GXColor t, int tile, f32 x, f32 y, f32 w, f32 h) {
    TexH** p = (TexH**)fn_80006A0C(e->res, tile);
    t.a = 0xe6;
    f32 tw = (*p)->x2, th = (*p)->x0;
    f32 u = 0.0f;
    fn_801BC88C(e->res, tile, t, 0x11, 0, x, y, x + w, y + h, u, u, tw, th);
}
#pragma pop
static inline void Adv(s16& x, int d) { x += d; }

#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off /* the name is an object of its own (lbl_804CE9D0) */
/* class of the help window process (fn_801A1A80 end, fn_8019FFD4 draw) */
void* lbl_80388A70[8] = {
    (void*)0x2003, (void*)"E_Help", (void*)0x1007, (void*)0x2004, (void*)fn_801A1A80,
    (void*)0x201A, (void*)fn_8019FFD4, 0,
};
/* class of the process that closes the help window on a key press */
void* lbl_80388A90[4] = { (void*)0x1100A, (void*)0x201A, (void*)fn_801A2384, 0 };
#pragma pop
#endif

void fn_8019FFE4(HelpWin* e, void* proc) {
    s16 w2;
    s16 w3;
    u32 mn;
    const char* key2;
    s16 xc;
    s16 wPow;
    s16 wHit;
    s16 wCrit;
    s16 wWgt;
    s16 wRng;
    s16 xx;
    const char* key1;
    int tw1;
    int tw2;
    HelpItemData* d0;
    s16 x;
    s16 y;
    int tile;
    f32 w;
    f32 h;
    f32 sx;
    f32 sy;
    GXColor col;
    char buf[0x18];
    if ((e->flags & 1) && e->time <= 0) {
        fn_80083B78(proc);
        return;
    }
    if (e->time > 0) {
        int d, t;
        e->time--;
        d = 8;
        t = 8 - e->time;
        e->x = fn_8017F68C(4, e->fromX, e->toX, t, d);
        e->y = fn_8017F68C(4, e->fromY, e->toY, t, d);
        e->winX = fn_8017F68C(4, e->winFromX, e->winToX, t, d);
        e->winY = fn_8017F68C(4, e->winFromY, e->winToY, t, d);
        e->w = fn_8017F68C(4, e->fromW, e->toW, t, d);
        e->h = fn_8017F68C(4, e->fromH, e->toH, t, d);
    }
    fn_8007E154();
    fn_8007E7DC(0xff);
    fn_8007E164();
    if (!(e->flags & 1) && !(e->flags & 2)) {
        fn_8007E154();
        fn_8007E4E4(0.0f, 0.0f, 3.0f, 1.0f);
        fn_8007E164();
        fn_800712E8(36.0f + e->x - 8.0f, 3.0f + e->y, 1);
    }
    sx = 1.0f;
    sy = sx;
    w = e->w;
    h = e->h;
    switch (e->kind) {
    case 1: { GXColor t2 = { 0xe9, 0xb7, 0x99, 0xff }; col = t2; break; }
    default: col = *(GXColor*)fn_800CD204(1); break;
    }
    if (e->w < 112.0f) { sx = e->w / 112.0f; w = 112.0f; }
    if (e->h < 57.0f) { sy = e->h / 57.0f; h = 57.0f; }
    fn_8007E154();
    fn_8007E5C0(e->winX, e->winY, 2.0f, 0.0f, 0.0f, sx, sy, 0.0f);
    fn_8007E164();
    tile = 0;
    if (e->kind == 1) tile = 9;
    Piece(e, col, tile, 0.0f, 0.0f, 72.0f, 24.0f);
    Piece(e, col, 1, 72.0f, 0.0f, w - 72.0f - 11.0f, 16.0f);
    Piece(e, col, 2, w - 11.0f, 0.0f, 16.0f, 16.0f);
    Piece(e, col, 4, 72.0f, 11.0f, w - 72.0f - 11.0f, 13.0f);
    Piece(e, col, 5, w - 11.0f, 11.0f, 16.0f, 13.0f);
    Piece(e, col, 3, 0.0f, 24.0f, 16.0f, h - 24.0f - 32.0f);
    Piece(e, col, 4, 11.0f, 24.0f, w - 11.0f - 11.0f, h - 24.0f - 32.0f);
    Piece(e, col, 5, w - 11.0f, 24.0f, 16.0f, h - 24.0f - 32.0f);
    Piece(e, col, 3, 0.0f, h - 32.0f, 16.0f, 21.0f);
    Piece(e, col, 4, 11.0f, h - 32.0f, w - 11.0f - 40.0f, 21.0f);
    Piece(e, col, 6, 0.0f, h - 11.0f, 16.0f, 16.0f);
    Piece(e, col, 7, 11.0f, h - 11.0f, w - 11.0f - 40.0f, 16.0f);
    tile = 8;
    if (e->kind == 1) tile = 0xa;
    Piece(e, col, tile, w - 40.0f, h - 32.0f, 40.0f, 32.0f);
    if (e->flags & 1) return;
    x = 15.0f + e->winX;
    y = 20.0f + e->winY;
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 1.0f, 1.0f);
    fn_8007E174(0, 0x13);
    fn_8007E74C((void*)fn_8019FF0C, 0);
    fn_8007E164();
    if (e->item) {
        if (Kind(e->item->d) == 0xb && (fn_801116B8(e->item)->x4 & 0x10)) {
            key1 = fn_8010FECC(Kind(e->item->d), 0);
            Label(fn_800D0864(key1), x, y);
            tw1 = fn_800CA3DC(fn_800D0864(key1), -1, 1.0f);
            xx = tw1 + x + 6;
            {
            HelpItemData* d = e->item->d;
            TXT(xx, y, "%s", fn_801113DC(d ? d->level : 0));
            }
            Adv(xx, 0x1e);
            fn_80290DDC(buf, "%d", fn_80110EB0(e->item));
            {
            w2 = fn_800CA3DC(buf, -1, 1.0f);
            Label(fn_800D0864("MP_WGT"), xx, y);
            Adv(xx, 0x37);
            TXT(xx - w2 / 2, y, "%d", fn_80110EB0(e->item));
            }
            Adv(xx, 0x19);
            Label(fn_800D0864("MP_RNG"), xx, y);
            Adv(xx, 0x46);
            {
            HelpItemData* d = e->item->d;
            if (fn_80291188(d ? d->id : 0, "IID_GODDESSROD") == 0) {
                strcpy(buf, fn_800D0864("MP_RNG_ALL"));
            } else {
                mn = d ? fn_801107B8(d, 0) : 0;
                if (mn == fn_801108F0(e->item->d)) {
                    d = e->item->d;
                    fn_80290DDC(buf, " %d", d ? fn_801107B8(d, 0) : 0);
                } else {
                    if (fn_801108F0(e->item->d) != 0xff) {
                        HelpItemData* d2 = e->item->d;
                        u32 m2 = d2 ? fn_801107B8(d2, 0) : 0;
                        fn_80290DDC(buf, "%d\x81|%d", m2, fn_801108F0(d2));
                    } else {
                        HelpItemData* d2 = e->item->d;
                        u32 m2 = d2 ? fn_801107B8(d2, 0) : 0;
                        fn_80290DDC(buf, "%d\x81|%s", m2, fn_800D0864("MP_MPOW_HF"));
                    }
                    Adv(xx, 0xc);
                }
            }
            }
            {
            w3 = fn_800CA3DC(buf, -1, 1.0f);
            TXT(xx - w3 / 2, y, buf);
            }
            {
            int i;
            for (i = 0; i < 2; i++) {
                if (e->line[i]) TXT(x, y + (i + 1) * 0x18, e->line[i]);
            }
            }
        } else {
            d0 = e->item->d;
            if (Kind(d0) == 0xf || Kind(d0) == 0xe) {
                { s16 yy = y; int i; for (i = 0; i < 3; i++) { if (e->line[i]) TXT(x, yy + i * 0x18, e->line[i]); } }
            } else {
                xc = x;
                if (Kind(d0) != 5 && Kind(d0) != 0xd) {
                    key2 = fn_8010FECC(Kind(d0), 0);
                    Label(fn_800D0864(key2), x, y);
                    tw2 = fn_800CA3DC(fn_800D0864(key2), -1, 1.0f);
                    xc = tw2 + x + 6;
                    {
                    HelpItemData* d2 = e->item->d;
                    TXT(xc, y, "%s", fn_801113DC(d2 ? d2->level : 0));
                    }
                    Adv(xc, 0x1e);
                }
                fn_80290DDC(buf, "%d", fn_80110DA8(e->item));
                wPow = fn_800CA3DC(buf, -1, 1.0f);
                Label(fn_800D0864("MP_POW"), xc, y);
                Adv(xc, 0x37);
                TXT(xc - wPow / 2, y, buf);
                Adv(xc, 0x19);
                fn_80290DDC(buf, "%d", fn_80110E00(e->item));
                wHit = fn_800CA3DC(buf, -1, 1.0f);
                Label(fn_800D0864("MP_HIT"), xc, y);
                Adv(xc, 0x37);
                TXT(xc - wHit / 2, y, buf);
                Adv(xc, 0x19);
                fn_80290DDC(buf, "%d", fn_80110E58(e->item));
                wCrit = fn_800CA3DC(buf, -1, 1.0f);
                Label(fn_800D0864("MP_CRIT"), xc, y);
                Adv(xc, 0x37);
                if (*(u64*)fn_801116B8(e->item) & 0x8000ULL) {
                    char* s = fn_800D0864("MD_IMPOSSIBLE");
                    int w5 = fn_800CA3DC(fn_800D0864("MD_IMPOSSIBLE"), -1, 1.0f);
                    TXT(xc - w5 / 2, y, s);
                } else {
                    TXT(xc - wCrit / 2, y, buf);
                }
                Adv(xc, 0x19);
                fn_80290DDC(buf, "%d", fn_80110EB0(e->item));
                wWgt = fn_800CA3DC(buf, -1, 1.0f);
                Label(fn_800D0864("MP_WGT"), xc, y);
                Adv(xc, 0x37);
                TXT(xc - wWgt / 2, y, "%d", fn_80110EB0(e->item));
                Adv(xc, 0x19);
                Label(fn_800D0864("MP_RNG"), xc, y);
                {
                HelpItemData* d3 = e->item->d;
                u32 m8 = d3 ? fn_801108D8(d3) : 0;
                d3 = e->item->d;
                u32 m10 = d3 ? fn_801107A0(d3, 0) : 0;
                if (m10 == m8) {
                    d3 = e->item->d;
                    fn_80290DDC(buf, " %d", d3 ? fn_801107A0(d3, 0) : 0);
                } else if (fn_801108D8(e->item->d) != 0xff) {
                    HelpItemData* d4 = e->item->d;
                    u32 m9 = d4 ? fn_801107A0(d4, 0) : 0;
                    fn_80290DDC(buf, "%d\x81|%d", m9, fn_801108D8(d4));
                } else {
                    HelpItemData* d4 = e->item->d;
                    u32 m9 = d4 ? fn_801107A0(d4, 0) : 0;
                    fn_80290DDC(buf, "%d\x81|%s", m9, fn_800D0864("MP_MPOW_HF"));
                }
                }
                wRng = fn_800CA3DC(buf, -1, 1.0f);
                TXT((s16)(xc + 0x46) - wRng / 2, y, buf);
                {
                int i;
                for (i = 0; i < 2; i++) {
                    if (e->line[i]) TXT(x, y + (i + 1) * 0x18, e->line[i]);
                }
                }
            }
        }
    } else {
        { s16 yy = y; int i; for (i = 0; i < 3; i++) { if (e->line[i]) TXT(x, yy + i * 0x18, e->line[i]); } }
    }
    fn_8007E154();
    fn_8007E7B4();
    fn_8007E164();
}
}
