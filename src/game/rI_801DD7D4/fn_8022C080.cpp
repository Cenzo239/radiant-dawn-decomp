/* fn_8022C080: left/right cursor movement in a name-entry row of up to 12 characters (plays the cursor sound,
   wraps only on a fresh press). Its two halves are the exact siblings fn_8022B9B8 (left) and fn_8022BA6C
   (right) inlined; here they are static inline copies so that this file does not define those functions.
   Levers: the siblings' bodies with `wrap` passed as `held == trig` (21 -> 16 words), and the character count
   as an inline over the array itself (`count(o->ch)`): as a parameter the walking pointer is coloured before
   the counter (pointer r4, counter r5, extended copy r6).
   The file also has the unit's data: the vtable of the line and the two constants of the cursor functions. */
#include "game/rI_801DD7D4/types.h"
extern "C" {
void fn_80253EE4(const char*, f32); /* play sound */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern s16 lbl_804CAA80, lbl_804CAA82;
#else
/* The last position of the cursor, for fn_8022B9B8 and for fn_8022BA6C. In the original these are the objects the
   compiler makes for the literal in `mn(n, 11)`, because `mn` takes references; they have a name here because the copies
   of the two functions below use the same objects. */
s16 lbl_804CAA80 = 11;
s16 lbl_804CAA82 = 11;

struct Row;
void fn_801D5884(void), fn_801D588C(void), fn_801E2424(void), fn_801E2924(void), fn_801E2DF8(void);
void fn_8022BCA0(void), fn_8022BE9C(void), fn_8022C080(Row*), fn_8022C244(void), fn_8022C298(void);
/* vtable of the name entry line (0x80 bytes, made by fn_8022C384) */
void* lbl_80390468[12] = {
    0, 0,
    (void*)fn_8022C298, /* 0x08 destructor */
    (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_8022BCA0, /* 0x1C draws the text */
    (void*)fn_8022BE9C, /* 0x20 draws the cursor */
    (void*)fn_801E2DF8, /* 0x24 the widgets' default input */
    (void*)fn_8022C080, /* 0x28 moves the cursor */
    (void*)fn_8022C244, /* 0x2C layout */
};
#endif
struct Pad { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual u32 v3c(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
extern Pad* lbl_804CB5B8;
}
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80371FA0) */
/* StringPool is scaffolding: fn_8022B880's two strings come first in the unit's pool, so the sound name is at
   0xa. It is not game code (not force_active: MWLD strips it). */
#pragma push
#pragma force_active off
void StringPool_8022C080(const char** p) {
    p[0] = "#X%02X";
    p[1] = "#x";
}
#pragma pop
struct Ch { char c[4]; };
struct Row { u8 p[0x40]; Ch ch[13]; s16 cur; };
static inline const s16& mn(const s16& a, const s16& b) { return b < a ? b : a; }
static inline int count(Ch* q) {
    int n = 0;
    while (*(int*)q != 0) {
        n++;
        q++;
    }
    return n;
}
static inline s16 length(Row* o) { return count(o->ch); }
/* fn_8022B9B8 */
static inline int moveLeft(Row* o, int wrap) {
    s16 n = length(o);
    const s16& m = mn(n, lbl_804CAA80);
    s16 last;
    int prev = o->cur;
    last = m;
    o->cur = prev - 1;
    if ((s16)(prev - 1) < 0) {
        o->cur = wrap != 0 ? last : 0;
    }
    if (prev != o->cur) {
        fn_80253EE4("SFX_SYS_NAME_WINDOW_MOVE2", 0.0f);
    }
    return o->cur;
}
/* fn_8022BA6C */
static inline int moveRight(Row* o, int wrap) {
    s16 n = length(o);
    const s16& m = mn(n, lbl_804CAA82);
    s16 last;
    int prev = o->cur;
    last = m;
    o->cur = prev + 1;
    if ((u32)(s16)(prev + 1) > (u32)last) {
        o->cur = wrap != 0 ? 0 : last;
    }
    if (prev != o->cur) {
        fn_80253EE4("SFX_SYS_NAME_WINDOW_MOVE2", 0.0f);
    }
    return o->cur;
}
extern "C" void fn_8022C080(Row* o) {
    if (!inputBlocked()) {
        u32 held = lbl_804CB5B8->v3c();
        u32 trig = lbl_804CB5B8->v48();
        if (held & 0x1100041) {
            moveLeft(o, held == trig);
        } else if (held & 0x2200102) {
            moveRight(o, held == trig);
        }
    }
}
