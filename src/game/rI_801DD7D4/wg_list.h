#ifndef RI_WG_LIST_H
#define RI_WG_LIST_H
/* Widget with a child list (0x4C bytes, vtable lbl_8038CAF0) as a real C++ class: the base of the shop, sell and
   convoy item lists.

   It lives in a header because its vtable is in the DOL: in a merged link unit every per-function file has a
   namespace of its own, so a class a file defines for itself refers to a vtable name nothing defines
   (__vt__Q25tu_f86WgList). Callers map the compiler's names to the original labels with a .symbols.json:
     {"__vt__8HbWidget": "lbl_8038CB1C", "__vt__6WgList": "lbl_8038CAF0"}
   Names are guesses. */
#include "game/rI_801DD7D4/hb_widget.h"

struct WgLink { WgLink* prev; WgLink* next; };
/* Child list (std::list layout). The end-node address has to come back from tail() for the lbl_8038CAF0 vtable
   store to survive. */
class WgKids {
public:
    int size; WgLink end;
    WgLink* tail() { return &end; }
    WgKids() : size(0) { reset(); }
    void reset() { WgLink* p = tail(); link(p, p); }
    static void link(WgLink* a, WgLink* b) { a->next = b; b->prev = a; }
};

class WgList : public HbWidget {
public:
    WgKids kids;
    virtual void v0();
    WgList(short x, short y, short w, short h, short z, int fl) : HbWidget(x, y, w, h, z, fl) {}
};

/* Calls a member function of T on every element of an array (std::for_each with std::mem_fun_ref): the item lists
   do this to their category lists. */
template <class T> struct WgCall {
    typedef void (T::*Fn)();
    Fn f;
    WgCall(Fn x) : f(x) {}
    void operator()(T& r) const { (r.*f)(); }
};
template <class T> static inline void wgEach1(T* b, T* e, const WgCall<T>& f) { for (; b != e; ++b) f(*b); }
template <class T> static inline void wgEach(T* b, T* e, WgCall<T> f) { wgEach1(b, e, f); }
#endif
