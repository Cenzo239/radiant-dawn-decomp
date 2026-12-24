/* Font: advance width of the character at s in the current font; returns the
   next character. Same lookup as fn_80077524/fn_800778A8 (in
   rJ_800799AC/fn_80077360.cpp, the same source file).
   The body is an inline taking the font. The bytes are read through signed
   chars and masked: the mask on the second byte makes it load first. */
#include "game/rJ_800799AC/font.h"

extern "C" {

#pragma use_lmw_stmw on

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

#define SEEK(f, code) \
    if (f->cur->code != (u16)code) { \
        b = (Glyph*)((u8*)f->hdr + f->hdr->glyphs); \
        e = b + f->count; \
        len0 = dist(b, e); \
        key = (u16)code; \
        first = b; \
        len = len0; \
        while (len > 0) { \
            half = len / 2; \
            mid = first + half; \
            if (mid->code < key) { \
                first = mid + 1; \
                len -= half + 1; \
            } else { \
                len = half; \
            } \
        } \
        f->cur = first; \
        if (e == f->cur || f->cur->code != (u16)code) { \
            key2 = lbl_804CA3B0; \
            first2 = b; \
            while (len0 > 0) { \
                half2 = len0 / 2; \
                mid2 = first2 + half2; \
                if (mid2->code < (u16)key2) { \
                    first2 = mid2 + 1; \
                    len0 -= half2 + 1; \
                } else { \
                    len0 = half2; \
                } \
            } \
            f->cur = first2; \
            if (e == f->cur || f->cur->code != 0x8199) { \
                f->cur = b; \
            } \
        } \
    }


static inline u8* getAdv(Font* f, u8* s, int* adv) {
    int code;
    int len;
    Glyph* mid2;
    Glyph* mid;
    Glyph* first2;
    Glyph* first;
    Glyph* e;
    Glyph* b;
    int key2;
    u16 key;
    int half2;
    int half;
    int len0;
    if (isSjis(s)) {
        code = ((((s8*)s)[0] & 0xFF) << 8) | (((s8*)s)[1] & 0xFF);
        s += 2;
    } else {
        code = s[0];
        s += 1;
    }
    SEEK(f, code)
    *adv = f->cur->adv;
    return (u8*)s;
}

u8* fn_800776F8(const u8* s, int* adv) {
    return getAdv(lbl_804CB598, (u8*)s, adv);
}
}
