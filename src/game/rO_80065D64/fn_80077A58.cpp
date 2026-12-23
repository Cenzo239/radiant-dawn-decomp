/* fn_80077A58: advance width of the Shift-JIS character at s in the current font.
 * The current font comes from a small getter; reading the global in place swaps r4 and r5. */
#include "game/rJ_800799AC/types.h"

struct Glyph {
    u16 code;  /* 0x00 */
    u16 cell;  /* 0x02 */
    u16 w;     /* 0x04 */
    u16 h;     /* 0x06 */
    u8 p08[4];
    s8 adv;    /* 0x0C */
    u8 p0D[3];
};

struct FontHdr {
    u8 p00[0x22];
    u16 glyphs; /* 0x22 */
};

struct Font {
    int v0;
    FontHdr* hdr; /* 0x04 */
    int count;    /* 0x08 */
    Glyph* cur;   /* 0x0C */
};

extern "C" {

extern Font* lbl_804CB598;
extern int lbl_804CA3B0;

static inline Font* curFont(void) {
    return lbl_804CB598;
}

static inline int dist(Glyph* const& a, Glyph* const& b) {
    return b - a;
}

static inline BOOL isSjis(const u8* s) {
    if (((s[0] >= 0x81 && s[0] <= 0x9F) || (s[0] >= 0xE0 && s[0] <= 0xFC))
        && ((s[1] >= 0x40 && s[1] <= 0x7E) || (s[1] >= 0x80 && s[1] <= 0xFC))) {
        return 1;
    }
    return 0;
}

int fn_80077A58(const u8* s) {
    Font* f;
    int half2;
    Glyph* b;
    Glyph* e;
    Glyph* first;
    Glyph* mid;
    Glyph* first2;
    Glyph* mid2;
    int len;
    int code;
    int len0;
    int half;
    int key2;
    u16 key;

    f = curFont();
    if (isSjis(s)) {
        code = (((u8*)s)[0] << 8) | ((u8*)s)[1];
    } else {
        code = ((u8*)s)[0];
    }
    if (f->cur->code != (u16)code) {
        b = (Glyph*)((u8*)f->hdr + f->hdr->glyphs);
        e = b + f->count;
        len0 = dist(b, e);
        key = (u16)code;
        first = b;
        len = len0;
        while (len > 0) {
            half = len / 2;
            mid = first + half;
            if (mid->code < key) {
                first = mid + 1;
                len -= half + 1;
            } else {
                len = half;
            }
        }
        f->cur = first;
        if (e == f->cur || f->cur->code != (u16)code) {
            /* not in the font: look up the replacement character */
            key2 = lbl_804CA3B0;
            first2 = b;
            while (len0 > 0) {
                half2 = len0 / 2;
                mid2 = first2 + half2;
                if (mid2->code < (u16)key2) {
                    first2 = mid2 + 1;
                    len0 -= half2 + 1;
                } else {
                    len0 = half2;
                }
            }
            f->cur = first2;
            if (e == f->cur || f->cur->code != 0x8199) {
                f->cur = b;
            }
        }
    }
    return f->cur->adv;
}

}
