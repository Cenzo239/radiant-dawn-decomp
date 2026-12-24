#include "game/rP_80105B04/rp.h"
#include "game/rP_80105B04/u_80109B18.h"
/* Chapters by number and by name, the kind of thing an identifier names (from its prefix), the articles of item names. */
extern "C" {
int fn_80291188(const char* a, const char* b);
int fn_802912A4(const char* a, const char* b, int n);

ChapterData* fn_8010B094(int id) {
    int n = lbl_804CB7D0;
    ChapterData* p = lbl_804CB7D4;
    int i;
    for (i = 0; i < n; i++) {
        if (p->id == id) return p;
        p++;
    }
    return 0;
}
ChapterData* fn_8010B100(const char* name) {
    int n;
    ChapterData* p;
    int i;
    i = 0;
    p = lbl_804CB7D4;
    n = lbl_804CB7D0;
    for (; i < n; i++, p++) {
        if (fn_80291188((const char*)p->name, name) == 0) return p;
    }
    return 0;
}
int fn_8010B260(u8* s) {
    if (s == 0) return 0;
    if (s[1] == 'I' && s[2] == 'D' && s[3] == '_') {
        switch ((s8)s[0]) {
        case 'P': return 1;
        case 'J': return 2;
        case 'I': return 3;
        case 'F': return 4;
        case 'E': return 6;
        case 'A': return 7;
        case 'S': return 9;
        case 'R': return 8;
        }
    }
    if (s[0] == 'M') {
        if (s[2] == '_' || s[4] == '_') return 5;
        if ((s8)s[1] == 'Y') return 5;
    }
    if (fn_802912A4((char*)s, "SFXC_", 5) == 0) return 0xA;
    return 0;
}
char* fn_8010B384(int a, int b) {
    if (b) {
        switch (a) {
        case 0: return "";
        case 1: return "A ";
        case 2: return "An ";
        case 3: return "The ";
        }
    } else {
        switch (a) {
        case 0: return "";
        case 1: return "a ";
        case 2: return "an ";
        case 3: return "the ";
        }
    }
    return "";
}
}
