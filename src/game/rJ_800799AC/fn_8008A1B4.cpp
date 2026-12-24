/* Memory stream: big-endian reads and writes, the constructor that allocates the buffer, and the class table. The other
 * two classes of streams and the inline virtual functions are in fn_800799AC.cpp. Names guessed. */
#include "game/rJ_800799AC/types.h"

extern "C" {

#if TARGET_PC
/* Host: same layout as the buffer class Block in rJ fn_800799AC.cpp (whose methods are
   this object's vtable slots) with 8-byte pointers: base 0, cur 8, size 16, owned 24,
   vtbl 32. MWCC puts the vptr after the base-class data (here at +0x10); clang would
   put it first, so the vtable stays a plain data member. */
typedef struct MemStream {
    u8* base;     /* 0x00 */
    u8* cur;      /* 0x08 */
    u32 size;     /* 0x10 */
    u32 sizeHi;   /* 0x14: Block reads size as a pointer-sized field */
    u8 owned;     /* 0x18 */
    void* vtbl;   /* 0x20 */
} MemStream;
#else
typedef struct MemStream {
    u8* base;     /* 0x00 */
    u8* cur;      /* 0x04 */
    u32 size;     /* 0x08 */
    u8 owned;     /* 0x0C */
    void* vtbl;   /* 0x10 */
} MemStream;
#endif

static inline u8 sGet(MemStream* s)
{
    return *s->cur++;
}

int fn_8008A1B4(MemStream* s)
{
    u32 a = sGet(s);
    a = (a << 8) & 0xff00;
    return a + sGet(s);
}

int fn_8008A1DC(MemStream* s)
{
    u32 a = sGet(s) << 24;
    a += sGet(s) << 16;
    a += sGet(s) << 8;
    return a + sGet(s);
}

f32 fn_8008A31C(MemStream* s)
{
    u32 a = sGet(s) << 24;
    a += sGet(s) << 16;
    a += sGet(s) << 8;
    a += sGet(s);
    return *(f32*)&a;
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_803810B0[];
FE10_PROTO void* fn_80077064(p32arg);
#else
/* Class table of a stream (BlockVt in fn_800799AC.cpp) */
typedef struct MemStreamVt {
    void* rtti;                          /* 0x00 no RTTI */
    int offset;                          /* 0x04 */
    void* (*buffer)(MemStream*);         /* 0x08 */
    void* (*length)(MemStream*);         /* 0x0C */
    void* (*position)(MemStream*);       /* 0x10 */
    MemStream* (*dtor)(MemStream*, int); /* 0x14 */
} MemStreamVt;
void* fn_8007A454(MemStream* s);
void* fn_8007A4DC(MemStream* s);
void* fn_8007A4F4(MemStream* s);
MemStream* fn_80079CE0(MemStream* s, int del);
/* The class of fn_8008A48C (over a given buffer) and fn_8008A4B0 (with a buffer of its own): the length is the size */
MemStreamVt lbl_803810B0 = {
    0, 0, fn_8007A454, fn_8007A4F4, fn_8007A4DC, fn_80079CE0,
};
void* fn_80077064(u32 size);
#endif

MemStream* fn_8008A4B0(MemStream* s, u32 size)
{
    u8* p;
    s->cur = NULL;
    s->base = NULL;
    s->size = 0;
    s->owned = 0;
    s->vtbl = &lbl_803810B0;
    p = (u8*)fn_80077064(size);
    s->cur = p;
    s->base = p;
    s->owned = 0;
    return s;
}

static inline BOOL sEq(MemStream* s, char* m)
{
    s8 c = sGet(s);
    return c == *m;
}

BOOL fn_8008A518(MemStream* s, char* m)
{
    if (sEq(s, m) && sEq(s, m + 1) && sEq(s, m + 2) && sEq(s, m + 3)) {
        return 1;
    }
    return 0;
}

static inline void sPut(MemStream* s, u8 v)
{
    *s->cur++ = v;
}

void fn_8008A5E4(MemStream* s, u32 v)
{
    sPut(s, v >> 24);
    sPut(s, v >> 16);
    sPut(s, v >> 8);
    sPut(s, v);
}

void fn_8008A628(
#if TARGET_PC
MemStream* s, u64 v
#else
MemStream* s, int pad, u64 v
#endif
)
{
    sPut(s, v >> 56);
    sPut(s, v >> 48);
    sPut(s, v >> 40);
    sPut(s, v >> 32);
    sPut(s, v >> 24);
    sPut(s, v >> 16);
    sPut(s, v >> 8);
    sPut(s, v);
}

void fn_8008A820(MemStream* s, u8* m)
{
    *s->cur++ = m[0];
    *s->cur++ = m[1];
    *s->cur++ = m[2];
    *s->cur++ = m[3];
}

}
