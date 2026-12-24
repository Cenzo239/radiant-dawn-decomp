/* fn_801B05F8: loads the picture resources and builds the picture list. The entry loop indexes the table (&q[i]): the
   strength-reduced index places `i = 0` differently for the scheduler than an explicit `q += 0x18` does, which gives
   the original order of the hoisted lis/addi of __files before the loop. */
#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/u_801B00C0.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036DCE0) */
extern "C" void fn_80079210(void*);

/* frees a new list node unless it was handed over */
template <class L, class N> class Gd {
public:
    L* list;
    N* node;
    ~Gd() { if (node != NULL) fn_80079210(node); }
};
/* MWCC also writes the destructor out of line, with the force_active flag of the place it is instantiated: here, so
   that the link drops the copy (every use is inlined). */
#pragma push
#pragma force_active off
template class Gd<TutList, TutNode>;
#pragma pop

extern "C" {
/* picture list setup */
struct E { E() {} char c; };
extern char lbl_80389464[];
extern char lbl_804CA798[8];
extern char __files[];
extern void* fn_80077064(const char*);
extern void* fn_80079150(int);
extern int fn_80290B48(void*, const char*, ...);
extern void fn_80291BD0(void);
extern void fn_801B3B3C(void* p, E e);
extern void fn_801B3E68(void* p, E e);
extern void fn_801B4280(void* p, E e);
extern void* fn_80078CCC(u32, const char*, int);
extern void* fn_80179660(void*);
extern void fn_8017980C(VWin*, int, int, int);
extern void fn_801798A8(VWin*, int);
extern void fn_8017985C(VWin*, int);
extern void fn_80179864(VWin*, int);
extern void fn_80179854(VWin*, f32);
extern void fn_80177284(void*, void*);
extern void fn_801B378C(void);

static inline void Push(TutList* l, TutNode* const& e, TutEntry* const& v, TutNode*& n) {
    n = (TutNode*)fn_80079150(0xC);
    if (n == NULL) {
        fn_80290B48(__files + 0xA0, lbl_80389464);
        fn_80291BD0();
    }
    Gd<TutList, TutNode> g;
    g.list = (TutList*)&l->last;
    g.node = n;
    {
        TutEntry** p = &g.node->val;
        if (p != NULL) *p = v;
    }
    g.node = NULL;
    e->prev->next = n;
    n->prev = e->prev;
    e->prev = n;
    n->next = e;
    l->size++;
}

static inline void S0(TutList* l) { E t; fn_801B3B3C(l, t); }
static inline void S1(TutList* l) { E t; fn_801B3E68(l, t); }
static inline void S2(TutList* l) { E t; fn_801B4280(l, t); }
static inline void D1(TutList* l) { S1(l); }
static inline void D0(TutList* l) { S0(l); }
static inline void D00(TutList* l) { D0(l); }
static inline void Sort(void) {
    switch (lbl_804CB9BC->x24) {
    case 0: D00(lbl_804CB9BC->list); break;
    case 1: D1(lbl_804CB9BC->list); break;
    case 2: S2(lbl_804CB9BC->list); break;
    }
}
void fn_801B05F8(void) {
    TutList* l;
    TutNode* nd;
    TutNode* e;
    u32 i;
    u32 n;
    TutEntry* q;
    lbl_804CB9BC->chapters = (const char**)fn_80077064("TUT_CHAPTER");
    lbl_804CB9BC->categories = (const char**)fn_80077064("TUT_CATEGORY");
    lbl_804CB9BC->initials = (const char**)fn_80077064("TUT_INITIAL");
    {
        u32* t = (u32*)fn_80077064("TUT_DATA"); /* the count, then the records */
        n = *t;
        q = (TutEntry*)(t + 1);
    }
    {
        TutList* nl = (TutList*)fn_80079150(0xC);
        if (nl != NULL) {
            nl->size = 0;
            { TutNode* z = (TutNode*)&nl->last; nl->first = z; nl->last = z; }
        }
        lbl_804CB9BC->list = nl;
    }
    for (i = 0; i < n; i++) {
        l = lbl_804CB9BC->list;
        e = (TutNode*)&l->last;
        TutEntry* v = &q[i];
        Push(l, e, v, nd);
    }
    Sort();
    {
        void* m = fn_80078CCC(0x2C, lbl_804CA798, 0);
        if (m) m = fn_80179660(m);
        lbl_804CB9BC->bar = (VWin*)m;
    }
    fn_8017980C(lbl_804CB9BC->bar, lbl_804CB9BC->x1C + 0x21E, lbl_804CB9BC->x20 + 0x10, 0x11C);
    fn_801798A8(lbl_804CB9BC->bar, 1);
    fn_8017985C(lbl_804CB9BC->bar, lbl_804CB9BC->list->size << 5);
    fn_80179864(lbl_804CB9BC->bar, 0x100);
    fn_80179854(lbl_804CB9BC->bar, 145.0f);
    fn_80177284((void*)fn_801B378C, lbl_804CB9B8);
}

}
