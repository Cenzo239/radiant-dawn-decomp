/* Disc error screen: start-up of the glyph cache, the message for a code and the height of a string. The cache and the
 * tables of the messages are defined in fn_8008A868.cpp. Names guessed. */
#include "game/rJ_800799AC/types.h"

extern "C" {

void fn_8008A868(void);
typedef struct Glyph {
    u8 pad0[0x120];
    u16 code;   /* 0x120 */
    u16 width;  /* 0x122 */
    u8 pad124[0x1c];
} Glyph;
typedef struct SysFont {
    Glyph* glyphs;
    int count;
} SysFont;
extern SysFont lbl_804CB5E8;
extern const char** lbl_80381190[]; /* by language, then by code; ends with a null pointer */
u32 fn_8031C044(void);

void fn_8008AEA8(void)
{
    SysFont* f = &lbl_804CB5E8;
    if (lbl_804CB5E8.glyphs == NULL) {
        f->glyphs = NULL;
        f->count = 0;
        fn_8008A868();
    }
}

/* The message for a code of fn_80022CCC, in English */
const char* fn_8008AECC(int i)
{
    return lbl_80381190[1][i];
}

static inline BOOL isDbcs(const u8* p)
{
    u8 c = p[0];
    if ((c >= 0x81 && c <= 0x9f) || (c >= 0xe0 && c <= 0xfc)) {
        c = p[1];
        if ((c >= 0x40 && c <= 0x7e) || (c >= 0x80 && c <= 0xfc)) {
            return 1;
        }
    }
    return 0;
}

int fn_8008B08C(const char* s)
{
    int d;
    int h;
    const char* p;
    if (*s == 0) {
        return 0;
    }
    p = s;
    h = 0x18;
    while (*p != 0) {
        if (*p == 10) {
            h += 0x18;
            p++;
        } else if ((u16)fn_8031C044() != 1) {
            p++;
        } else {
            d = 0;
            if ((u16)fn_8031C044() == 1) {
                d = isDbcs((u8*)p);
            }
            if (d != 0) {
                p += 2;
            } else {
                p++;
            }
        }
    }
    return h;
}

}
