/* fn_801B09D0: std::find_if over the picture list with a by-value predicate object (holds the key), then std::distance:
   index of the first entry whose key for the current sort mode equals the current one plus d. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
struct PE { s8 a0; s8 a1; s8 a2; s8 a3; s8 a4; };
struct Node { Node* prev; Node* next; PE* val; };
struct PList { u32 x0; Node s; };
struct LData { u8 pad[0x18]; PList* list; u8 p2[8]; int x24; };
extern LData* lbl_804CB9BC;
int fn_801B09D0(Node** cur, u8 d);
}
struct It {
    Node* p;
    It() {}
    It(Node* n) : p(n) {}
    PE*& operator*() const { return p->val; }
    It& operator++() { p = p->next; return *this; }
};
static inline BOOL operator!=(const It& a, const It& b) { return a.p != b.p; }
struct P0 { s8 k; P0(u8 x) : k(x) {} bool operator()(PE* e) const { return e->a0 >= 0 && k == e->a2; } };
struct P1 { s8 k; P1(u8 x) : k(x) {} bool operator()(PE* e) const { return e->a0 >= 0 && k == e->a1; } };
struct P2 { s8 k; P2(u8 x) : k(x) {} bool operator()(PE* e) const { return e->a0 >= 0 && k == e->a4; } };
static inline It Find0(It first, It last, P0 k) { while (first != last && !k(*first)) ++first; return first; }
static inline It Find1(It first, It last, P1 k) { while (first != last && !k(*first)) ++first; return first; }
static inline It Find2(It first, It last, P2 k) { while (first != last && !k(*first)) ++first; return first; }
static inline int Dist2(It first, It last) { int n = 0; while (first != last) { ++first; n++; } return n; }
static inline int Dist(const It& first, const It& last) { return Dist2(first, last); }
int fn_801B09D0(Node** cur, u8 d) {
    LData* l = lbl_804CB9BC;
    PList* li = l->list;
    It r;
    It b(li->s.next);
    It e(&li->s);
    switch (l->x24) {
    case 0:
        r = Find0(b, e, P0((u8)(d + (*cur)->val->a2)));
        break;
    case 1:
        r = Find1(b, e, P1((u8)(d + (*cur)->val->a1)));
        break;
    case 2:
        r = Find2(b, e, P2((u8)(d + (*cur)->val->a4)));
        break;
    }
    return Dist(b, r);
}
