/* Find a character's glyph in the current font; returns the next character */
#include "game/rJ_800799AC/font.h"

u8* fn_80077524(Font* f, const u8* s, void** pix, u32* w, u32* h, int* adv);

static inline u8* find(const u8* s, void** pix, u32* w, u32* h, int* adv) {
    return fn_80077524(lbl_804CB598, s, pix, w, h, adv);
}

u8* fn_80077D18(const u8* s, void** pix, u32* w, u32* h, int* adv) {
    return find(s, pix, w, h, adv);
}
