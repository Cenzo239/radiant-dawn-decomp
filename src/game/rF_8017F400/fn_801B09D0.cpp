/* fn_801B09D0: std::find_if over the picture list with a by-value predicate object (holds the key), then std::distance:
   index of the first entry whose key for the current sort mode equals the current one plus d. */
#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/u_801B00C0.h"
#pragma auto_inline off
extern "C" int fn_801B09D0(TutNode** cur, u8 d);
struct It {
    TutNode* p;
    It() {}
    It(TutNode* n) : p(n) {}
    TutEntry*& operator*() const { return p->val; }
    It& operator++() { p = p->next; return *this; }
};
static inline BOOL operator!=(const It& a, const It& b) { return a.p != b.p; }
struct P0 { s8 k; P0(u8 x) : k(x) {} bool operator()(TutEntry* e) const { return e->id >= 0 && k == e->chapter; } };
struct P1 { s8 k; P1(u8 x) : k(x) {} bool operator()(TutEntry* e) const { return e->id >= 0 && k == e->category; } };
struct P2 { s8 k; P2(u8 x) : k(x) {} bool operator()(TutEntry* e) const { return e->id >= 0 && k == e->initial; } };
static inline It Find0(It first, It last, P0 k) { while (first != last && !k(*first)) ++first; return first; }
static inline It Find1(It first, It last, P1 k) { while (first != last && !k(*first)) ++first; return first; }
static inline It Find2(It first, It last, P2 k) { while (first != last && !k(*first)) ++first; return first; }
static inline int Dist2(It first, It last) { int n = 0; while (first != last) { ++first; n++; } return n; }
static inline int Dist(const It& first, const It& last) { return Dist2(first, last); }
int fn_801B09D0(TutNode** cur, u8 d) {
    TutMenu* l = lbl_804CB9BC;
    TutList* li = l->list;
    It r;
    It b(li->first);
    It e((TutNode*)&li->last);
    switch (l->x24) {
    case 0:
        r = Find0(b, e, P0((u8)(d + (*cur)->val->chapter)));
        break;
    case 1:
        r = Find1(b, e, P1((u8)(d + (*cur)->val->category)));
        break;
    case 2:
        r = Find2(b, e, P2((u8)(d + (*cur)->val->initial)));
        break;
    }
    return Dist(b, r);
}
