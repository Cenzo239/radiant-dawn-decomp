/* fn_80204A08: removes from the eight category lists every entry owned by `owner` (called by fn_802038BC). Eight-list
 * sibling of fn_801FEA10: only the list count, the offsets and the string pool differ. Proposed name:
 * eraseByOwner(owner). See fn_801FEA10.cpp for the guessed classes and for the levers, which are the same here
 * (the error text through the label of the shared string pool and the cast self-copy in lengthError included). */
#include "game/rI_801DD7D4/types.h"
extern "C" {
extern char lbl_8036FBC0[]; /* the string pool of this translation unit */
extern char lbl_80387C78[];
extern char __files[];
int fn_80290B48(void*, const char*, ...);
void fn_80291BD0(void) __attribute__((noreturn)); /* abort */
void* fn_80079150(u32);
void fn_80079210(void*);
void* memcpy(void*, const void*, u32);
void* memset(void*, int, u32);
}

typedef unsigned long sz;
typedef void* T;
static inline sz const& Max(sz const& a, sz const& b) { return a < b ? b : a; }

struct SplitBuffer {
    T* first;
    sz size;
    sz cap;
    void* alloc;
    sz start;
    SplitBuffer(sz z, void* a) { first = (T*)z; size = z; cap = z; alloc = a; start = z; }
    ~SplitBuffer() { if (first) { size = 0; fn_80079210(first); } }
};
struct Buf3 {
    T* first;
    sz size;
    sz cap;
    Buf3(sz z) { first = (T*)z; size = z; cap = z; }
    ~Buf3() { if (first) { size = 0; fn_80079210(first); } }
};
static inline void msgOut(const char* m, void* f) {
    fn_80290B48(f, m);
    fn_80291BD0();
}
static inline void lengthError() {
    const char* why = lbl_8036FBC0 + 0x68; /* "vector length error" */
#if !TARGET_PC
    why = (const char*)(int)why;
#endif
    msgOut(why, __files + 0xa0);
}
struct PVec {
    T* data;
    sz size;
    sz cap;
    PVec() { data = 0; size = 0; cap = 0; }
    void shrink(sz n) { size -= n; }
    ~PVec() { if (data) { int n = ((u8*)data + size) - (u8*)data; shrink(n); fn_80079210(data); } }
    T* begin() { return data; }
    T* end() { return data + size; }
    void* block() const { return data; } /* the storage as untyped memory */
    sz getSize() const { return size; }
    static long dist(T* a, T* const& b) { return b - a; }
};
static inline void* opNew(sz k) {
    void* p = fn_80079150(k);
    if (p == 0) {
        fn_80290B48(__files + 0xa0, lbl_80387C78);
        fn_80291BD0();
    }
    return p;
}
static inline T* allocT(sz k) {
    return (T*)opNew(k * sizeof(T));
}
static inline void reserve(PVec* v, sz n) {
    if (n > v->cap) {
        Buf3 buf(0);
        if (n > 0x3FFFFFFF) {
            lengthError();
        }
        buf.first = allocT(n);
        buf.cap = n;
        unsigned long cnt = PVec::dist(v->begin(), v->end());
        T* old = v->begin();
        memcpy(buf.first + buf.size, old, cnt * sizeof(T));
        memset(old, 0, cnt * sizeof(T));
        buf.size += cnt;
        v->size = 0;
        sz oc = v->cap;
        v->cap = buf.cap;
        buf.cap = oc;
        T* od = v->data;
        v->data = buf.first;
        buf.first = od;
        v->size = buf.size;
        buf.size = 0;
    }
}
/* `old` is the caller's: the block the elements are moved out of when the vector grows. */
static inline void push_back(PVec* v, T x, T*& old) {
    sz nc;
    sz cc;
    sz s;
    sz c;
    sz ns;
    sz n;
    unsigned long cnt;
    sz oc;
    T* od;
    s = v->size;
    c = v->cap;
    if (s < c) {
        ns = s + 1;
        v->size = ns;
        v->data[ns - 1] = x;
    } else {
        if (0x3FFFFFFF - c < 1) {
            lengthError();
        }
        SplitBuffer buf(0, &v->cap);
        n = v->getSize() + 1 - v->cap;
        cc = v->cap;
        if (n > 0x3FFFFFFF - cc) {
            lengthError();
        }
        sz t2;
        sz t1;
        if (cc < 0x15555555) {
            t1 = (cc + 1) * 3 / 5;
            nc = cc + Max(t1, n);
        } else if (cc < 0x2AAAAAAA) {
            t2 = (cc + 1) / 2;
            nc = cc + Max(t2, n);
        } else {
            nc = 0x3FFFFFFF;
        }
        if (nc > 0x3FFFFFFF) {
            lengthError();
        }
        buf.first = allocT(nc);
        buf.cap = nc;
        buf.start = v->size;
        (buf.first + buf.start)[buf.size] = x;
        buf.size++;
        old = (T*)v->block();
        cnt = PVec::dist(old, old + v->size);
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

/* category list node: value plus the unit that owns the item */
struct LN { LN* prev; LN* next; void* val; void* owner; };
struct RG { u32 size; LN* prev; LN* next; };
struct SS { u8 p[0x68]; s16 cur[8]; u8 p78[0x10]; RG l[8]; };
struct Pr { int pad; void* v; Pr(void* x) { v = x; } };
struct LI {
    LN* p;
    LI(LN* q) : p(q) {}
    LI(LI const& o) : p(o.p) {}
    void operator++() { p = p->next; }
    void* operator*() const { return p->val; }
};
static inline bool ne(LI const& a, LI const& b) { return a.p != b.p; }
static inline LI fnd(LI b, LI e, Pr p) { while (ne(b, e) && *b != p.v) ++b; return b; }
/* remove the entry holding `it` from whichever of the eight lists has it */
static inline void eraseItem(SS* s, void* it) {
    for (int j = 0; j < 8; j++) {
        RG* r = &s->l[j];
        LI fi = fnd(LI(r->next), LI((LN*)&r->prev), Pr(it));
        LN* f = fi.p;
        if (ne(fi, LI((LN*)&r->prev))) {
            f->prev->next = f->next;
            f->next->prev = f->prev;
            fn_80079210(f);
            {
                u32 left = --r->size;
                s16* c = &s->cur[j];
                if (*c >= left) *c = left - 1;
            }
            break;
        }
    }
}
static inline void eraseAll(SS* s, T* it, T* e) { for (; it != e; ++it) eraseItem(s, *it); }
#pragma use_lmw_stmw on
extern "C" void fn_80204A08(SS* s, void* owner) {
    LN* n;
    LN* end;
    T x;
    T* old;
    for (int c = 0; c < 8; c++) {
        RG* r = &s->l[c];
        PVec v;
        reserve(&v, 7);
        n = r->next;
        end = (LN*)&r->prev;
        for (; n != end; n = n->next) {
            if (n->owner == owner) {
                x = n->val;
                push_back(&v, x, old);
            }
        }
        eraseAll(s, v.begin(), v.end());
    }
}
#pragma use_lmw_stmw off
