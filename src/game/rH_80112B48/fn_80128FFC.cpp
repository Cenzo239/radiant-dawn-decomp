/* fn_80128FFC: std::string::substr(pos, n) const, from MSL's basic_string (short strings kept in the object).
 * The result is built in the caller's return slot by the (str, pos, n) constructor, inlined here.
 * strSub is that constructor's work written out as one body: the original's stack slots are those of a single
 * inline's own locals (from the top: n, rest2, len, rest). It is a static function so that its message lands in
 * the file's string pool. abort() is declared noreturn: the original still knows len == n after the error path.
 * fn_80128AA0 calls it as s.substr(0, s.size() - 1). */
#include "game/rH_80112B48/types.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80369170) */

struct Str;
/* forward_iterator_tag, passed by value to pick a replace() overload; its byte is never set. */
struct FwdTag {
    FwdTag() {}
    char c;
};

extern "C" {
extern u8 __files[];
void fn_80290B48(void*, const char*, ...);                          /* fprintf */
void fn_80291BD0(void) __attribute__((noreturn));                   /* abort */
void fn_80079210(void*);                                            /* operator delete */
void fn_80024EFC(Str*, u32);                                        /* reserve(n) */
Str* fn_800250B0(Str*, u32, u32, const char*, const char*, FwdTag); /* replace(pos, n1, first, last) */
}

/* Pool-order helper: the strings fn_80128AA0 puts at the start of the shared pool lbl_80369170. */
void StringPool(const char** p) {
    p[0] = "3";
    p[1] = "2";
    p[2] = "1";
}

static inline const u32& umin(const u32& a, const u32& b) { return b < a ? b : a; }
static inline void strErr(const char* msg) { fn_80290B48(__files + 0xa0, msg); fn_80291BD0(); }
/* A by-value return keeps the tag and its argument copy in the original's stack order. */
static inline FwdTag makeTag() { return FwdTag(); }

struct Str {
    union {
        struct { u32 isLong : 1; u32 cap : 31; u32 size; char* data; } l;
        struct { u8 isLong : 1; u8 size : 7; char data[11]; } s;
        u32 w[3];
    };

    u32 size() const { return l.isLong == 0 ? s.size : l.size; }

    Str(const Str& str, u32 pos, u32 n);
    ~Str() {
        if (l.isLong) {
            fn_80079210(l.data);
        }
    }
};

static inline void strSub(Str* self, const Str& str, u32 pos, u32 n) {
    self->w[0] = 0;
    self->w[1] = 0;
    self->w[2] = 0;

    u32 strSize = str.size();
    u32 room;
    if (pos <= strSize) {
        u32 rest = strSize - pos;
        room = umin(n, rest);
    } else {
        room = 0;
    }
    fn_80024EFC(self, room);

    u32 len = n;
    u32 srcSize;
    const char* src;
    if (str.l.isLong == 0) {
        src = str.s.data;
        srcSize = str.s.size;
    } else {
        src = str.l.data;
        srcSize = str.l.size;
    }
    if (pos > srcSize) {
        strErr("basic_string: out_of_range");
    }
    src += pos;
    u32 rest2 = srcSize - pos;
    len = umin(len, rest2);
    fn_800250B0(self, 0, 0, src, src + len, makeTag());
}

inline Str::Str(const Str& str, u32 pos, u32 n) { strSub(this, str, pos, n); }

#if !TARGET_PC
/* Pool end: the messages of basic_string's reserve() and replace() follow this function's. The TU had
   its own weak copies of both; the link kept others (fn_80024EFC, fn_800250B0), the strings stayed.
   This dead helper (force_active off, dead-stripped; declared, so the TU generator keeps it) makes
   the three in order. */
void fe10_pool_order_80128FFC(const char** s);
#pragma push
#pragma force_active off
void fe10_pool_order_80128FFC(const char** s) {
    s[0] = "basic_string: out_of_range";
    s[1] = "basic_string::reserve length_error";
    s[2] = "basic_string: length_error";
}
#pragma pop
#endif

extern "C" Str fn_80128FFC(const Str* str, u32 pos, u32 n) {
    return Str(*str, pos, n);
}
