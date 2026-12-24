/* fn_8023E8EC: archive/file entry manager, make room in the MEM2 list (sB). Same function as
   fn_8023E264 (MEM1 list, sA) with the other list; see fn_8023E264.cpp for the behaviour, the
   proposed name and the levers. */
#include "game/rI_801DD7D4/fe_tu.h"
extern "C" {
extern void* lbl_804CBF90;
extern void* lbl_804CBF94;
extern char lbl_80387C78[];
extern char lbl_804CAAA8[7];
extern char __files[];
u64 OSGetTime(void);
u64 fn_8028C418(u64, u64);
void fn_8029C20C(const char*, int, const char*, ...);
int fn_80290B48(void*, const char*, ...);
void fn_80291BD0(void) __attribute__((noreturn)); /* abort */
void* fn_80079150(u32);
void fn_80079210(void*);
FE* fn_802BC2A4(void*, FE*);
void fn_802BC238(void*, FE*);
void fn_802FAED4(void*);
void fn_80320978(s64);
void fn_8023B894(FE*);
void fn_8023B9D8(FE*);
void fn_80078E24(u32);
void fn_8030E3F4(void*, u32);
void fn_8030EC2C(void*, FE*);
}
class VD { public: virtual void d(int); };
struct NList { void* head; void* tail; u16 num; u16 off; };
typedef FE* T;
#pragma pool_strings on
#pragma readonly_strings on
/* The earlier strings of this translation unit's pool (lbl_80372758), so that "vector length
   error" lands at its original offset 0xF. */
void StringPool(const char** p) {
    p[0] = ".cmp";
    p[1] = ".pak";
    p[2] = ".cms";
}
static inline void msgOut(const char* m, void* f) {
    fn_80290B48(f, m);
    fn_80291BD0();
}
static inline void lengthError() {
    msgOut("vector length error", __files + 0xa0);
}
static inline u32 const& Max(u32 const& a, u32 const& b) { return a < b ? b : a; }

/* Buf3, SplitBuffer and PVec stand in for MSL's std::vector<T*> and its split buffer: reserve and
   push_back fill the new block in the buffer, swap, and the buffer's destructor frees the old one. */
struct Buf3 {
    T* first;
    u32 size;
    u32 cap;
    Buf3(u32 z) { first = (T*)z; size = z; cap = z; }
    ~Buf3() { if (first) { size = 0; fn_80079210(first); } }
};
struct SplitBuffer {
    T* first;
    u32 size;
    u32 cap;
    void* alloc;
    u32 start;
    SplitBuffer(u32 z, void* a) { first = (T*)z; size = z; cap = z; alloc = a; start = z; }
    ~SplitBuffer() { if (first) { size = 0; fn_80079210(first); } }
};
struct PVec {
    T* data;
    u32 size;
    u32 cap;
    PVec() { data = 0; size = 0; cap = 0; }
    ~PVec() { if (data) { int n = ((u8*)data + size) - (u8*)data; size -= n; fn_80079210(data); } }
    T* begin() { return data; }
    T* end() { return data + size; }
    u32 getSize() const { return size; }
    static int dist(T* const& a, T* const& b) { return b - a; }
};
static inline T* allocate(u32 n) {
    T* p = (T*)fn_80079150(n * sizeof(T));
    if (p == 0) {
        fn_80290B48(__files + 0xa0, lbl_80387C78);
        fn_80291BD0();
    }
    return p;
}
static inline void reserve(PVec* v, u32 n) {
    if (n > v->cap) {
        Buf3 buf(0);
        if (n > 0x3FFFFFFF) {
            lengthError();
        }
        T* mem = allocate(n);
        buf.first = mem;
        buf.cap = n;
        n = PVec::dist(v->begin(), v->end());
        T* old = v->begin();
        memcpy(buf.first + buf.size, old, n * sizeof(T));
        memset(old, 0, n * sizeof(T));
        buf.size += n;
        v->size = 0;
        u32 oc = v->cap;
        v->cap = buf.cap;
        buf.cap = oc;
        T* od = v->data;
        v->data = buf.first;
        buf.first = od;
        v->size = buf.size;
        buf.size = 0;
    }
}
static inline void push_back(PVec* v, void* const& p) {
    T const& x = (T const&)p;
    u32 nc;
    u32 s;
    u32 c;
    u32 ns;
    u32 n;
    T* mem;
    u32 cnt;
    T* old;
    u32 oc;
    T* od;
    s = v->size;
    c = v->cap;
    if (s < c) {
        ns = s + 1;
        v->size = ns;
        v->data[ns - 1] = x;
    } else {
        if (0x3FFFFFFFUL - c < 1) {
            lengthError();
        }
        SplitBuffer buf(0, &v->cap);
        n = v->getSize() + 1 - c;
        if (n > 0x3FFFFFFF - c) {
            lengthError();
        }
        u32 t2;
        u32 t1;
        if (c < 0x15555555) {
            t1 = (c + 1) * 3 / 5;
            nc = c + Max(t1, n);
        } else if (c < 0x2AAAAAAA) {
            t2 = (c + 1) / 2;
            nc = c + Max(t2, n);
        } else {
            nc = 0x3FFFFFFF;
        }
        if (nc > 0x3FFFFFFF) {
            lengthError();
        }
        mem = (T*)fn_80079150(nc * sizeof(T));
        if (mem == 0) {
            fn_80290B48(__files + 0xa0, lbl_80387C78);
            fn_80291BD0();
        }
        buf.first = mem;
        buf.cap = nc;
        buf.start = v->size;
        (buf.first + buf.start)[buf.size] = x;
        buf.size++;
        cnt = PVec::dist(v->begin(), v->end());
        old = v->begin();
        buf.start -= cnt;
        memcpy(buf.first + buf.start, old, cnt * sizeof(T));
        memset(old, 0, cnt * sizeof(T));
        buf.size += cnt;
        v->size = 0;
        oc = v->cap;
        v->cap = buf.cap;
        buf.cap = oc;
        od = v->data;
        v->data = buf.first;
        buf.first = od;
        v->size = buf.size;
        buf.size = 0;
    }
}

struct Guard {
    VO0N* m;
    Guard(VO0N* l) : m(l) { m->v08(); }
    ~Guard() { m->v10(); }
};
static inline u32 listSize(NList* l) {
    if (!(l != NULL)) fn_8029C20C(lbl_804CAAA8, 0xcf, lbl_80390C64);
    return l->num;
}
static inline int flg(FE* e, int m) { return e->flags & m; }
static inline void waitDone(FE* c) {
    fn_802FAED4(c->task);
    while (!(c->flags & 0x00230000)) {
        fn_80320978((s64)5 * ((*(u32*)0x800000F8 >> 2) / 1000));
        if (c->name[0] == 0) break;
    }
}
static inline void freeData(u32 p) {
    if ((p & 0xF0000000) != 0x90000000) {
        u32 q = p;
        if (p != 0) q = p;
        fn_80078E24(q);
    } else {
        u32 q = p;
        if (p != 0) q = p;
        fn_8030E3F4(lbl_804CBF90, q);
    }
}
/* Wait for each entry's read, then release its data, unlink it and free the entry itself. */
static inline void unloadAll(T* it, T* end) {
    for (; it != end; ++it) {
        FE* e = *it;
        if (e->name[0] == 0) continue;
        if (flg(e, 0x10000000)) continue;
        waitDone(e);
        if (e->name[0] != 0) {
            VO0N* k;
            if (flg(e, 0x00200000)) {
                fn_8023B894(e);
                fn_8023B9D8(e);
            }
            freeData(e->data);
            k = (VO0N*)sLock;
            k->v08();
            if ((e->data & 0xF0000000) != 0x90000000) {
                fn_802BC238(sA, e);
            } else {
                fn_802BC238(sB, e);
            }
            k->v10();
            ((VD*)e)->d(-1);
            fn_8030EC2C(lbl_804CBF94, e);
        }
    }
}
extern "C" {
#pragma push
#pragma use_lmw_stmw on
void fn_8023E8EC(s8 h, int mode) {
    PVec v;
    {
        Guard g((VO0N*)sLock);
        u32 now = fn_8028C418(OSGetTime(), *(u32*)0x800000F8 >> 2);
        FE* e;
        reserve(&v, listSize((NList*)sB));
        for (e = fn_802BC2A4(sB, NULL); e != NULL; e = fn_802BC2A4(sB, e)) {
            if (e->name[0] == 0) continue;
            if (e->rc != 0) continue;
            if (h >= 0 && h != e->a4b) continue;
            if (e->data == 0) continue;
            if (!flg(e, 0x30000) && !flg(e, 0x200000)) continue;
            if (flg(e, 0x10000000)) continue;
            switch (mode) {
            case 0:
                if (flg(e, 0x1000)) continue;
                break;
            case 0x2000:
                if (!flg(e, 0x2000)) continue;
                break;
            case 0x1000:
                break;
            }
            if (flg(e, 0x80000) && now < e->a58 + 1) continue;
            push_back(&v, (void* const&)e);
        }
    }
    unloadAll(v.begin(), v.end());
}
#pragma pop
}
