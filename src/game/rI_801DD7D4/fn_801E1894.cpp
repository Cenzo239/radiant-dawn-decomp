/* fn_801E1894: draw of a multi-line text label: the string is copied to the stack and split at
   newlines with strtok, one line per row height. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036ED78) */
extern "C" {
struct C4 { u8 c[4]; };
void fn_8007E154(void);
void fn_8007E164(void);
void fn_8007E174(int, u32);
void fn_8007E720(f32);
void fn_8007E74C(void (*)(void*, void*), void*);
void fn_8007E7B4(void);
int fn_800CB0FC(f32, int);
void fn_800800D4(int);
void fn_80080308(void);
void fn_80080330(f32, f32);
void fn_80080508(C4*);
void fn_80080C24(const char*);
void fn_801E2204(void*, void*, void*);
void fn_801E2104(void* p, void* arg);
u32 strlen(const char*);
char* strcpy(char*, const char*);
char* fn_8029135C(char*, const char*); /* strtok */
}
struct XY { s16 x, y; };
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual C4* v34(); virtual int v38(); virtual int v3C();
    virtual const char* v40(); virtual int v44();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; void* parent; u8 p40[8]; XY a48; XY a4c;
};
static inline void setR(MV* o, s16 a, s16 b, s16 c, s16 d) { o->a48.x = a; o->a48.y = b; o->a4c.x = c; o->a4c.y = d; }
/* Colour copy with walking pointers: the walked pointer keeps the address of `d` in its own register. */
static inline C4* cp(C4* d, const C4* s) {
    u8* p = d->c;
    const u8* q = s->c;
    *p++ = *q++;
    *p++ = *q++;
    *p++ = *q++;
    *p = *q;
    return d;
}
#if !TARGET_PC
/* Pool order: the pool starts with the "" of the labels without a text (fn_801E10E4), and behind the separators of this
   function it has the two messages of basic_string::replace (fn_800250B0, called by fn_801E10E4's push_back), so the
   original file had a copy of it that the link dropped. This dead helper (force_active off, dead-stripped; declared, so
   the TU generator keeps it) makes the four. */
extern "C" void fe10_pool_order_801E1894(const char** s);
#pragma push
#pragma force_active off
extern "C" void fe10_pool_order_801E1894(const char** s) {
    s[0] = "";
    s[1] = "\n\0";
    s[2] = "basic_string: out_of_range";
    s[3] = "basic_string: length_error";
}
#pragma pop
#endif
/* The separators "\n\0" take three bytes in the pool; fn_8021E734, which splits a text the same way, has them too. */
extern "C" void fn_801E1894(MV* o, void* a) {
    s16 x;
    int y;
    s16 y0;
    s16 h;
    char* tok;
    const char* s;
    o->v18(a);
    x = o->tx;
    y0 = o->ty;
    h = o->v44();
    y = (s16)(y0 + ((h - fn_800CB0FC(1.0f, -1)) >> 1));
    s = o->v40();
    if (s != NULL) {
        C4 k;
        char* buf = (char*)__alloca(strlen(s) + 1);
        strcpy(buf, s);
        setR(o, 0, 0, o->ix1 - o->ix0, o->iy1 - o->iy0);
        fn_801E2204(o, &o->a48, &o->a48);
        fn_801E2204(o, &o->a4c, &o->a4c);
        fn_8007E154();
        fn_8007E74C(fn_801E2104, &o->a48);
        fn_8007E720(-1.0f);
        fn_8007E174(0, (u16)(o->flags | 3));
        fn_8007E164();
        for (tok = fn_8029135C(buf, "\n\0"); tok != NULL; tok = fn_8029135C(NULL, "\n\0")) {
            fn_800800D4(5);
            fn_80080330(x, (s16)y);
            fn_80080508(cp(&k, o->v34()));
            fn_80080C24(tok);
            fn_80080308();
            y += o->v44();
        }
        fn_8007E154();
        fn_8007E7B4();
        fn_8007E164();
    }
}
