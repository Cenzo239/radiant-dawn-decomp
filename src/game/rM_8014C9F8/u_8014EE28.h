/* Message log (unit 8014EE28-80150AC0): what the per-function files of the unit share.
 * Types only: fn_8014EABC.cpp also feeds the snow unit (fn_8014EABC), so the data is defined in the .cpp files, each
 * object at the place among the functions that gives the original layout. */
#ifndef U_8014EE28_H
#define U_8014EE28_H

#include "game/rM_8014C9F8/types.h"

struct Color {
    u8 r, g, b, a;
};

/* The log, lbl_80413F10: a ring of text lines. It holds the lines of the talk so far, or one whole message that
 * fn_8014F288 wrote into it (a "yell", after its picture file window/FE8Yell.tpl). */
struct Msg {
    char names[0x10][0x20]; /* 0x0000: yell: face ids of the speakers */
    char lines[0x100][0x40]; /* 0x0200 */
    int who;        /* 0x4200: yell: the speaker, index of names */
    int last;       /* 0x4204 */
    char cur[0x18]; /* 0x4208: talk: face id of the speaker */
    u8 pad4220[0xC];
    int cnt;        /* 0x422C */
    int line;       /* 0x4230 */
    int col;        /* 0x4234 */
    u8 fresh;       /* 0x4238 */
    u8 pad4239;
    s16 h423A;      /* 0x423A */
    s16 scroll;     /* 0x423C */
    s8 dir;         /* 0x423E */
    s8 speed;       /* 0x423F */
    s16 alpha;      /* 0x4240 */
    s16 dalpha;     /* 0x4242 */
    void* obj;      /* 0x4244 */
    u8 b4248;       /* 0x4248: 1: yell */
};

/* The speakers of the yells, lbl_80369E70. The position in the table is also the number of the face in
 * window/FE8Yell.tpl. Its two users, fn_8014F288 and fn_8014FF44, search a copy that they make inside their loops. They
 * declare it without const and never see its definition (fn_8014EABC.cpp): with the constant initialiser in sight MWCC
 * makes the copy only once, in front of the loop. */
struct YellFace {
    const char* key; /* face id; 0 ends the table */
    int col;         /* colour of the text, index of lbl_80386D90 */
};
struct YellFaces {
    YellFace e[0x2F];
};

#endif
