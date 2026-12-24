/* fn_801B0B58: like fn_801B09D0 but walking the list backwards with reverse iterators: finds the last entry whose
   key (by sort mode) equals the current one plus d, and returns its distance from the list head minus one.
   The predicate object holds the key as u8 and compares it as s8 (the sign extension is hoisted out of the loop).
   The reverse iterator carries a scratch copy for operator* (tmp), as in MSL. */
#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/u_801B00C0.h"
#pragma auto_inline off
extern "C" s8 fn_801B0B58(TutNode** cur, u8 d);
struct It {
    TutNode* p;
    It() {}
    It(TutNode* n) : p(n) {}
    TutEntry*& operator*() const { return p->val; }
    It& operator++() { p = p->next; return *this; }
    It& operator--() { p = p->prev; return *this; }
};
static inline BOOL operator!=(const It& a, const It& b) { return a.p != b.p; }
struct RI {
    It tmp;
    It cur;
    RI() {}
    RI(It n) : cur(n) {}
    It base() const { return cur; }
    TutEntry* operator*() { tmp = base(); --tmp; return tmp.p->val; }
    RI& operator++() { --cur; return *this; }
};
static inline BOOL operator!=(const RI& a, const RI& b) { return a.base() != b.base(); }
struct P0 { u8 k; P0(u8 x) : k(x) {} bool operator()(TutEntry* e) const { return e->id >= 0 && (s8)k == e->chapter; } };
struct P1 { u8 k; P1(u8 x) : k(x) {} bool operator()(TutEntry* e) const { return e->id >= 0 && (s8)k == e->category; } };
struct P2 { u8 k; P2(u8 x) : k(x) {} bool operator()(TutEntry* e) const { return e->id >= 0 && (s8)k == e->initial; } };
static inline RI Find0(RI first, RI last, P0 k) { while (first != last && !k(*first)) ++first; return first; }
static inline RI Find1(RI first, RI last, P1 k) { while (first != last && !k(*first)) ++first; return first; }
static inline RI Find2(RI first, RI last, P2 k) { while (first != last && !k(*first)) ++first; return first; }
static inline int Dist2(RI first, RI last) { int n = 0; while (first != last) { ++first; n++; } return n; }
static inline int Dist(const RI& first, const RI& last) { return Dist2(first, last); }
s8 fn_801B0B58(TutNode** cur, u8 d) {
    RI r;
    RI rb((TutNode*)&lbl_804CB9BC->list->last);
    RI re(lbl_804CB9BC->list->first);
    switch (lbl_804CB9BC->x24) {
    case 0:
        r = Find0(rb, re, P0((u8)(d + (*cur)->val->chapter)));
        break;
    case 1:
        r = Find1(rb, re, P1((u8)(d + (*cur)->val->category)));
        break;
    case 2:
        r = Find2(rb, re, P2((u8)(d + (*cur)->val->initial)));
        break;
    }
    return Dist(r, re) - 1;
}
