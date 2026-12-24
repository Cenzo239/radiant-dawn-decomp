/* Static initialiser of the glyph cache, which is defined in game/rJ_800799AC/fn_8008A868.cpp. */
#include "game/rJ_800799AC/types.h"

typedef struct GlyphCache {
    void* buf; /* the glyphs, sorted by character code */
    int count;
} GlyphCache;
extern GlyphCache lbl_804CB5E8;

void fn_8008B5F8(void) {
    lbl_804CB5E8.buf = 0;
    lbl_804CB5E8.count = 0;
}
