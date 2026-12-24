/* fn_80264034: exact. The per-page block is reached as `&pages[page]` of a real array: with a cast
 * pointer the shared zero is coloured before `q`. */
/* Dictionary menu: open the entry list at a given entry */
#include "game/rN_8025EEF0/types.h"

/* per-page cursor block */
struct Page {
    s16 cur;
    s16 x, y, sx, sy, ex, ey, t;
    f32 pos, from, to;      /* scroll */
    int time, timeMax;
};
struct DictMenuState {
    u8 pad0[4];
    int mode;               /* 0x04 */
    u8 pad8[8];
    void*** list;           /* 0x10 */
    int count;              /* 0x14 */
    s16 page;               /* 0x18 */
    s16 x, y, sx, sy, ex, ey, t;
    Page pages[2];          /* 0x28 */
    u8 m70;                 /* 0x70 */
    u8 pad71[3];
    void* m74;              /* 0x74 */
};

extern "C" {

extern DictMenuState* lbl_804CC004;
extern void* lbl_804CC000;
void fn_800C4240(void* p);
void fn_800C3FD0(void* p);
void* fn_800C6118(void* a, int b, int c, int d, void* e);
void* fn_80076F54(void* s);
void fn_80264204(int page, int cur, int instant);

static inline void setPage(int page) {
    DictMenuState* st = lbl_804CC004;
    st->sx = 0x46;
    st->sy = page * 0x18 + 0x42;
    st->ex = 0x46;
    st->ey = page * 0x18 + 0x42;
    st->t = 0;
    st->page = page;
}

static inline void updateInfo(void) {
    Page* q = &lbl_804CC004->pages[lbl_804CC004->page];
    if (lbl_804CC004->m74 != 0) {
        fn_800C4240(lbl_804CC004->m74);
        lbl_804CC004->m74 = 0;
    }
    if (lbl_804CC004->page == 0 && lbl_804CC004->mode == 1) {
        u8* u = (u8*)fn_80076F54(*lbl_804CC004->list[q->cur]);
        if (u != 0) {
            fn_800C3FD0(*(void**)(u + 0x10));
            lbl_804CC004->m74 = fn_800C6118(*(void**)(u + 0x10), 0, 0, 0x640E, lbl_804CC000);
        }
    }
}

void fn_80264034(int cur) {
    DictMenuState* st = lbl_804CC004;
    st->mode = 1;
    lbl_804CC004->page = 0;
    st->pages[0].cur = cur;
    int n = lbl_804CC004->count;
    f32 from;
    f32 top;
    int lim = n - 8;
    if (cur > lim) {
        top = lim;
    } else {
        top = cur;
    }
    if (top < 0.0f) {
        top = 0.0f;
    }
    from = st->pages[0].pos;
    Page* pg = &lbl_804CC004->pages[lbl_804CC004->page];
    lim = n - 9;
    if (top > lim) {
        top = lim;
    }
    if (top < 0.0f) {
        top = 0.0f;
    }
    pg->from = from;
    pg->to = top;
    pg->timeMax = 1;
    pg->time = 1;
    fn_80264204(0, cur, 1);
    setPage(0);
    updateInfo();
}

}
