#include "game/rA_800068A0/types.h"

/* fn_800250B0: MSL std::basic_string<char>::replace(pos, n1, first, last, forward_iterator_tag). */

struct FwdTag { FwdTag() {} char c; };

struct Str {
    union {
        struct { u32 lng : 1; u32 cap : 31; u32 len; char* ptr; } l;
        struct { u8 lng : 1; u8 len : 7; char buf[11]; } s;
        u32 w[3];
    };
};

extern "C" {
extern u8 __files[];
extern char lbl_80378DB4[];
extern char lbl_804CA058[1];
extern char lbl_804CA059[1];
extern void* fn_80079150(u32);
extern void fn_80079210(void*);
extern void fn_80290B48(void*, const char*, ...);
extern void fn_80291BD0(void);
extern void* memmove(void*, const void*, u32);
extern void* memcpy(void*, const void*, u32);
Str* fn_800250B0(Str* s, u32 pos, u32 n1, const char* f, const char* last, FwdTag tag);
}

#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80361118) */
/* Scaffolding: sets the offsets of the unit's string pool in this file, not game code. It is not force_active, so
   the linker strips it, and it has a name of its own. */
#pragma push
#pragma force_active off
void StringPool_800250B0(const char** p) {
    p[0] = "";
    p[1] = "RID_SALLY_BGMASK";
    p[2] = "MESS_AUXILIARY_HELP00";
    p[3] = "MESS_AUXILIARY_HELP01";
    p[4] = "MESS_AUXILIARY_HELP02";
    p[5] = "MESS_AUXILIARY_HELP03";
    p[6] = "MESS_AUXILIARY_HELP04";
    p[7] = "MESS_AUXILIARY_HELP05";
    p[8] = "SFX_SYS_ENEMY_UNIT_SELECT1";
    p[9] = "SFX_SYS_ENEMY_UNIT_CANCEL1";
    p[10] = "SFX_SYS_CANCEL1";
    p[11] = "MESS_COMMON_HELP00";
    p[12] = "basic_string::reserve length_error";
}
#pragma pop

static inline void err(const char* msg) { fn_80290B48(__files + 0xA0, msg); fn_80291BD0(); }
static inline const u32& umin(const u32& a, const u32& b) { return b < a ? b : a; }
/* A by-value return keeps the caller's tag object and its argument copy in the original order. */
static inline FwdTag makeTag() { return FwdTag(); }
static inline void copy(const char* f, const char* l, char* d) { memmove(d, f, (u32)l - (u32)f); }
static inline char* alloc(u32 n) {
    char* p = (char*)fn_80079150(n);
    if (p == 0) err(lbl_80378DB4);
    return p;
}

#pragma use_lmw_stmw on
Str* fn_800250B0(Str* s, u32 pos, u32 n1, const char* f, const char* last, FwdTag tag) {
    u32 lng, newlen;
    char* data;
    u32 size, cap, m, n2, tail;
    lng = s->l.lng;
    if (!lng) {
        data = (char*)s + 1;
        size = s->s.len;
        cap = 0xB;
    } else {
        data = s->l.ptr;
        size = s->l.len;
        cap = s->l.cap;
    }
    if (pos > size) err("basic_string: out_of_range");
    m = umin(n1, size - pos);
    n2 = last - f;
    if (n2 > 0x7FFFFFFE || (newlen = size - m) > 0x7FFFFFFE - n2) err("basic_string: length_error");
    newlen = n2 + (u32)newlen;  /* the cast keeps this operand order */
    tail = size - (pos + m);
    if (newlen >= cap) {
        u32 c = (cap + 0xF) & ~0xF;
        while (c < newlen + 1) c = (c * 2 + 0xF) & ~0xF;
        char* d = alloc(c);
        if (pos != 0) memcpy(d, data, pos);
        char* q = d + pos;
        copy(f, last, q);
        if (tail != 0) memcpy(q + n2, data + pos + m, tail);
        d[newlen] = lbl_804CA058[0];
        if (lng) fn_80079210(data);
        else s->l.lng = 1;
        s->l.ptr = d;
        s->l.len = newlen;
        s->l.cap = c;
    } else {
        Str t;
        for (int i = 0; i < 3; i++) t.w[i] = 0;
        if (tail != 0 && data + pos + n2 < last && last <= data + size) {
            u32 tmpLng = t.l.lng;
            u32 tmpSize = !tmpLng ? t.s.len : t.l.len;
            fn_800250B0(&t, 0, tmpSize, f, last, makeTag());
            f = t.l.lng ? t.l.ptr : (char*)&t + 1;
        }
        if (tail != 0) memmove(data + pos + n2, data + pos + m, tail);
        memmove(data + pos, f, n2);
        data[newlen] = lbl_804CA059[0];
        if (!lng) s->s.len = newlen;
        else s->l.len = newlen;
        if (t.l.lng) fn_80079210(t.l.ptr);
    }
    return s;
}
