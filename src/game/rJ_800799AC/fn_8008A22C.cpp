/* fn_8008A22C: read a big-endian 64-bit value from a memory stream (the other widths are in fn_8008A1B4.cpp). */
#include "game/rJ_800799AC/types.h"

extern "C" {

typedef struct MemStream {
    u8* base;     /* 0x00 */
    u8* cur;      /* 0x04 */
    u32 size;     /* 0x08 */
    u8 owned;     /* 0x0C */
    void* vtbl;   /* 0x10 */
} MemStream;

static inline u8 sGet(MemStream* s)
{
    return *s->cur++;
}

u64 fn_8008A22C(MemStream* s) {
    u64 a;
    a = (u64)sGet(s) << 56;
    a += (u64)sGet(s) << 48;
    a += (u64)sGet(s) << 40;
    a += (u64)sGet(s) << 32;
    a += (u64)sGet(s) << 24;
    a += (u64)sGet(s) << 16;
    a += (u64)sGet(s) << 8;
    a += sGet(s);
    return a;
}

}
