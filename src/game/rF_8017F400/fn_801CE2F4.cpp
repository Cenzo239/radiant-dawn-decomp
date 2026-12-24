#include "game/rF_8017F400/types.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036EA00) */

extern "C" {
typedef struct Pt { f32 x, y, z; } Pt;
typedef struct MX { u8 pad[4]; s16 x4; u8 pad6[0x92]; void* x98; void* x9C; void* xA0; } MX;
typedef struct PS {
    u8 pad[0x30];
    MX* x30;
    u8 x34;
    u8 pad35;
    s16 x36; /* row */
    u8 pad38[2];
    s16 x3A; /* x */
    s16 x3C; /* y of row 0 */
    u8 x3E, x3F;
    char x40[0x20];
    int x60;
} PS;

/* Scaffolding, not game code: the pool offsets of the strings of fn_801CD994 .. fn_801CE068, which come first. */
#pragma push
#pragma force_active off
void StringPool_801CE2F4(const char** p) {
    p[0] = "r_hand";
    p[1] = "EID_HANDPOWDER";
    p[2] = "\x8D\x82\x82\xB3";
    p[3] = "\x94\xAD\x93\xAE\x8D\x82\x93\x78";
    p[4] = "";
    p[5] = "font";
}
#pragma pop
extern void* fn_800E4278(const char*, void*);
extern char* strcpy(char*, const char*);
extern void fn_800E48C8(void*, Pt*);
extern void fn_800E465C(void*, void*);
extern void fn_801CE010(void* p, void* arg);
extern void fn_801CE068(void* p);
extern void fn_801CE174(void* p);
extern void fn_801CE130(void* p);

static inline Pt rowPos(PS* p) {
    int y = p->x3C + p->x36 * 0x24;
    int x = p->x3A;
    Pt a = {0.0f, 0.0f, 0.0f};
    a.x = x;
    a.y = y;
    return a;
}

/* Opens a one-line message window; proposed name: createMessageLine */
void fn_801CE2F4(const char* s, u32 f, void* parent) {
    PS* p;
    int x = 0;
    int y = 0;
    int z = 0;
    if (f & 1) x = 0;
    if (f & 2) x = 0x260;
    if (f & 8) y = 0x50;
    if (f & 4) { y = 0x190; z = 1; }
    if (f) {
        p = (PS*)fn_800E4278("EID_SKILLPANEL", parent);
        p->x60 = 0;
        p->x30->x98 = (void*)fn_801CE068;
        p->x30->x9C = (void*)fn_801CE174;
        p->x30->xA0 = (void*)fn_801CE130;
        strcpy(p->x40, s);
        p->x3A = x;
        p->x3C = y;
        p->x3E = z;
        p->x3F = 0;
        p->x34 = 1;
        p->x30->x4 = 4;
        p->x36 = 0;
        Pt pos = rowPos(p);
        fn_800E48C8(p, &pos);
        fn_800E465C((void*)fn_801CE010, p);
    }
}
}
