/* fn_8023CD24: archive/file entry manager, unload every entry that belongs to heap group h.
   Under the manager's lock the entries of the group are collected into two local std::vector<FE*>,
   one from the MEM1 list (sA) and one from the MEM2 list (sB, without the entries flagged 0x80000).
   After that each MEM1 entry is unloaded, unlinked and freed, unless it has a parent entry
   (0x10000000). Each MEM2 entry is released until its reference count is zero (the last release
   frees it) and leaves the group. Same vector template as fn_8023E264.cpp.
   Proposed name: unloadGroup(heap).
   Levers (all of them only decide which value gets which register):
   - the lock pointer is a plain local of the function (with a guard object it was coloured before
     the base of the statics);
   - in push_back one variable holds the old capacity and then the old buffer. With opt_lifetimes off
     it stays one register for both (r30); as two variables the capacity takes the lower free one;
   - the end of each unload loop is an iterator object, so it is coloured with the loop constants,
     while `it` stays a pointer;
   - the list size is read straight into a local, and `entry` is declared before the iterators;
   - the buffer's old size is a named local: without it the copy of v->size gets r0 instead of r5.
   Stand-ins, not claimed as the original spelling: abort declared noreturn, the void* const& cast in
   push_back, 0x3FFFFFFFUL in the first length check, the pointer distance in ~PVec, the repeated
   `q = p` in freeData (it leaves the original's dead null check), the pool-order helper. */
#include "game/rI_801DD7D4/fe_tu.h"
#pragma opt_lifetimes off
extern "C" {
extern void* lbl_804CBF90;
extern void* lbl_804CBF94;
extern char lbl_80387C78[];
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
int fn_80238EE8(FE*);
}
#if TARGET_PC
extern "C" { extern char lbl_804CAAA8[7]; }
#else
extern "C" { char lbl_804CAAA8[7] = "list.h"; } /* file name in the list accessor's assertion */
#endif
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

/* Buf3, SplitBuffer, It and PVec stand in for MSL's std::vector<T*>, its split buffer and its
   iterator: reserve and push_back fill the new block in the buffer, swap, and the buffer's
   destructor frees the old one. */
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
struct It {
    T* p;
    It(T* q) : p(q) {}
};
struct PVec {
    T* data;
    u32 size;
    u32 cap;
    PVec() { data = 0; size = 0; cap = 0; }
    ~PVec() { if (data) { int n = ((u8*)data + size) - (u8*)data; size -= n; fn_80079210(data); } }
    T* begin() { return data; }
    T* end() { return data + size; }
    It last() { return It(data + size); }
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
    u32 old; /* the old capacity, then the old buffer */
    u32 ns;
    u32 n;
    T* mem;
    u32 cnt;
    u32 oc;
    T* od;
    s = v->size;
    old = v->cap;
    if (s < old) {
        ns = s + 1;
        v->size = ns;
        v->data[ns - 1] = x;
    } else {
        if (0x3FFFFFFFUL - old < 1) {
            lengthError();
        }
        SplitBuffer buf(0, &v->cap);
        n = v->getSize() + 1 - old;
        if (n > 0x3FFFFFFF - old) {
            lengthError();
        }
        u32 t2;
        u32 t1;
        if (old < 0x15555555) {
            t1 = (old + 1) * 3 / 5;
            nc = old + Max(t1, n);
        } else if (old < 0x2AAAAAAA) {
            t2 = (old + 1) / 2;
            nc = old + Max(t2, n);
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
        u32 used = buf.size;
        (buf.first + buf.start)[used] = x;
        buf.size = used + 1;
        cnt = PVec::dist(v->begin(), v->end());
        old = (u32)v->begin();
        buf.start -= cnt;
        memcpy(buf.first + buf.start, (T*)old, cnt * sizeof(T));
        memset((T*)old, 0, cnt * sizeof(T));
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

static inline NList* checked(NList* l) {
    if (!(l != NULL)) fn_8029C20C(lbl_804CAAA8, 0xcf, lbl_80390C64);
    return l;
}
static inline int flg(FE* e, int m) { return e->flags & m; }
static inline FE* par(FE* e) { return e->parent; }
/* One reference less, parents included: fn_80238EE8 with its first levels inlined. */
static inline void dec4(FE* e) { if (flg(e, 0x10000000) != 0) fn_80238EE8(par(e)); --e->rc; }
static inline void dec3(FE* e) { if (flg(e, 0x10000000) != 0) dec4(par(e)); --e->rc; }
static inline void dec2(FE* e) { if (flg(e, 0x10000000) != 0) dec3(par(e)); --e->rc; }
static inline void dec1(FE* e) { if (flg(e, 0x10000000) != 0) dec2(par(e)); --e->rc; }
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
/* Release the entry's data, unlink it from its list and free the entry itself. */
static inline void freeE(FE* c) {
    if (c->name[0] != 0) {
        VO0N* k;
        if (flg(c, 0x00200000)) {
            fn_8023B894(c);
            fn_8023B9D8(c);
        }
        freeData(c->data);
        k = (VO0N*)sLock;
        k->v08();
        if ((c->data & 0xF0000000) != 0x90000000) {
            fn_802BC238(sA, c);
        } else {
            fn_802BC238(sB, c);
        }
        k->v10();
        ((VD*)c)->d(-1);
        fn_8030EC2C(lbl_804CBF94, c);
    }
}
static inline void drop(FE* e) {
    if (e->name[0] == 0) return;
    if (flg(e, 0x10000000)) return;
    waitDone(e);
    freeE(e);
}
/* Give back one reference; the last one frees the entry. */
static inline void relE(FE* e) {
    waitDone(e);
    if (e->name[0] != 0) {
        e->a58 = fn_8028C418(OSGetTime(), *(u32*)0x800000F8 >> 2);
        if (flg(e, 0x10000000) != 0) dec1(par(e));
        u16 n = e->rc - 1;
        e->rc = n;
        if (n == 0) {
            if (flg(e, 0x200000)) fn_8023B894(e);
            if ((!flg(e, 0x200000) || flg(e, 0x120)) && !flg(e, 0x10000000)) {
                waitDone(e);
                freeE(e);
            }
        }
    }
}
extern "C" {
#pragma push
#pragma use_lmw_stmw on
void fn_8023CD24(s8 h) {
    PVec v1;
    PVec v2;
    VO0N* lock;
    FE* e;
    FE* entry;
    lock = (VO0N*)sLock;
    lock->v08();
    u32 n1 = checked((NList*)sA)->num;
    reserve(&v1, n1);
    u32 n2 = checked((NList*)sB)->num;
    reserve(&v2, n2);
    for (e = fn_802BC2A4(sA, NULL); e != NULL; e = fn_802BC2A4(sA, e)) {
        if (e->name[0] == 0) continue;
        if (h != e->a4b) continue;
        push_back(&v1, (void* const&)e);
    }
    for (e = fn_802BC2A4(sB, NULL); e != NULL; e = fn_802BC2A4(sB, e)) {
        if (e->name[0] == 0) continue;
        if (h != e->a4b) continue;
        if (flg(e, 0x80000)) continue;
        push_back(&v2, (void* const&)e);
    }
    lock->v10();
    It end1 = v1.last();
    for (T* it = v1.begin(); it != end1.p; ++it) {
        entry = *it;
        drop(entry);
    }
    It end2 = v2.last();
    for (T* it = v2.begin(); it != end2.p; ++it) {
        if ((*it)->name[0] == 0) continue;
        while ((*it)->rc != 0) relE(*it);
        (*it)->a4b = -1;
    }
}
#pragma pop
}
