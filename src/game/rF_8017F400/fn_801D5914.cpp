/* Help window, the widget with the help text of the menus (HbHelpBar in game/helpbar.h): drawing of the text, drawing of
 * the background and destructor. fn_801D5BB0.cpp has the set-up of the text and the class table.
 *
 * fn_801D5914: alignment of the text (+0x4C: 0 left, 1 centred, 2 right, using the text width fn_800CA3DC(str, -1,
 * scale)), vertical centring with the font height fn_800CB0FC(scale, -1), then the small-string text at +0x40 (inline at
 * +0x41 or heap pointer at +0x48) in colour +0x50 at scale +0x54. What its match needs:
 *  - `case 0: x = (s16)x;` keeps case 0 as its own block (the original's extra `cmpwi 0; bge` and lone `b`); the
 *    statement does nothing (x already holds an s16);
 *  - the text width goes through textW(), an inline with the callee's own parameter order, so the scale is loaded before
 *    the string-select branch;
 *  - the scale is read into a local before the vertical position, `sh` comes after `room`, `int y;` is declared at
 *    function level. */
#include "game/rR_80175E5C/menu.h"

#define F(p, t, o) (*(t*)((u8*)(p) + (o)))
#define WIDSEL(w, sh) ((sh) ? (char*)(w) + 0x41 : F(w, char*, 0x48))

/* Slots by offset in the class table. */
class Widget {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18(void*);
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
};

extern "C" {
int fn_800CA3DC(const char*, int, f32);
int fn_800CB0FC(f32, int);
void fn_800800D4(int);
void fn_80080330(f32, f32);
void fn_80080A94(f32);
void fn_80080C24(const char*);
void fn_80080308();
void fn_80080508(Color);
void* fn_800CD204(int);
void fn_8007E154();
void fn_8007E164();
void fn_8007E174(void*, u16);
void fn_8007E720(f32);
void fn_80079210(void*);
void fn_801D7574(int, int, int, int, int);

static inline int textW(const char* s, int i, f32 f) { return fn_800CA3DC(s, i, f); }

void fn_801D5914(Widget* w, void* a) {
    int ww;
    int y;
    s16 pad;
    w->v2C();
    w->v18(a);
    fn_8007E154();
    fn_8007E720(-1.0f);
    fn_8007E174(0, F(w, int, 0x38) | 0x13);
    fn_8007E164();
    pad = F(w, s16, 0x5C);
    ww = F(w, s16, 0xE) - F(w, s16, 0xA);
    int x = F(w, s16, 0x58);
    s16 room = (s16)ww - (x + pad);
    int sh = !(F(w, u32, 0x40) >> 31);
    if (WIDSEL(w, sh) != NULL) {
        switch (F(w, int, 0x4C)) {
        case 0:
            x = (s16)x;
            break;
        case 1:
            x = (s16)(x + ((room - textW(WIDSEL(w, sh), -1, F(w, f32, 0x54))) >> 1));
            break;
        case 2:
            x = (s16)((s16)ww - (pad + textW(WIDSEL(w, sh), -1, F(w, f32, 0x54))));
            break;
        default:
            break;
        }
        int h = (s16)(F(w, s16, 0x10) - F(w, s16, 0xC));
        f32 sc = F(w, f32, 0x54);
        y = F(w, s16, 0x5A);
        y = (y + (h - fn_800CB0FC(sc, -1))) >> 1;
        fn_800800D4(5);
        fn_80080330((s16)x, y);
        fn_80080A94(F(w, f32, 0x54));
        fn_80080508(*(Color*)fn_800CD204(F(w, u8, 0x50)));
        fn_80080C24((F(w, u32, 0x40) >> 31) == 0 ? (char*)w + 0x41 : F(w, char*, 0x48));
        fn_80080308();
    }
}

/* Background: the strip of fn_801D7574 behind the text, unless +0x60 is 0. */
void fn_801D5B34(Widget* w) {
    w->v14();
    switch (F(w, int, 0x60)) {
    case 1:
        fn_801D7574(0, 0, (s16)(F(w, s16, 0xE) - F(w, s16, 0xA)), (s16)(F(w, s16, 0x10) - F(w, s16, 0xC)), F(w, int, 0x38));
        break;
    case 0:
        break;
    }
}

/* Deleting destructor: frees the text if it is on the heap. */
u8* fn_801D5D54(u8* w, int del) {
    if (w != NULL) {
        if (w != NULL && (w + 0x40) != NULL && (F(w, u32, 0x40) >> 31) != 0) fn_80079210(F(w, void*, 0x48));
        if (del > 0) fn_80079210(w);
    }
    return w;
}
}
