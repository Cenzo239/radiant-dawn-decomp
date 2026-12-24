/* fn_8024044C (0x320): talk list window, rebuild from the talk table. Deletes every row of the list, adds one row per
 * talk entry that may be shown (its info record is named "CONV_INFO_DATA_" + chapter name + "_" + entry name) and puts
 * the cursor back.
 * Exact, from wip/fn_8024044C.cpp (43 words, registers only). Lever: the inline depth at which each value is created.
 * Inline locals take their saved registers from the shallowest inline to the deepest, so the string length has to come
 * from a deeper inline than the new row and the list node, and the end node from a nested accessor. The string helpers
 * therefore follow the layers of MSL's std::string (operator+= -> append -> replace(size(), 0, s)) and the list ones
 * those of std::list::push_back. Class, helper and field names are guesses.
 * Compiler names: __vt__8ConvItem = lbl_80390F30, __nw__FUl = fn_80079150. */
#include "game/rS_8023FD30/types.h"
#pragma auto_inline off

/* MSL std::string: long form, or up to 10 characters in place. */
struct String {
    union {
        struct { u32 isLong : 1; u32 cap : 31; u32 size; char* data; } l;
        struct { u8 isLong : 1; u8 size : 7; char data[11]; } s;
        u32 w[3];
    };
};
struct FwdTag { FwdTag() {} char c; }; /* std::forward_iterator_tag */

/* A row of the list. */
class Item {
public:
    virtual ~Item();
    virtual const char* name();
    virtual int v10();
    virtual int v14();
    virtual int v18();
    virtual int v1C();
    virtual int v20();
    int kind;
    Item(int k) : kind(k) {}
};
class ConvItem : public Item {
public:
    virtual ~ConvItem();
    int index;
    void* info;
    ConvItem(int i, void* p) : Item(1), index(i), info(p) {}
};

/* std::list<Item*>: size, then the end node. */
struct ListNode { ListNode* prev; ListNode* next; Item* val; };
struct ItemList { s32 size; ListNode* prev; ListNode* next; };
struct ListWin {
    u8 pad00[0x56];
    s16 cursor;
    u8 pad58[0x6C - 0x58];
    ItemList items;
};
struct NamedThing { const char* name; };

extern "C" {
extern char lbl_80372780[]; /* strings: +0x2D "CONV_INFO_DATA_", +0x3D "_" */
extern char lbl_803CAB38[];
extern char lbl_80389464[];
extern char __files[];
int fn_80290B48(void*, const char*, ...); /* fprintf */
void fn_80291BD0(void);                   /* abort */
void fn_80079210(void*);                  /* operator delete */
void* fn_80079150(int);                   /* operator new */
u32 strlen(const char*);
void fn_80024EFC(String*, u32); /* string::reserve */
void fn_800250B0(String*, u32, u32, const char*, const char*, FwdTag); /* string::replace(pos, n, first, last) */
int fn_800A06F8(void);
int fn_800A07B8(int);
int fn_800A08F0(int);
char* fn_800A074C(int);
NamedThing* fn_8006074C(void*);
void* fn_80076F54(const char*);
void fn_8024076C(ListWin*, u32);
}

static inline u32 strSize(const String* s) { return s->l.isLong == 0 ? s->s.size : s->l.size; }
static inline const char* strData(const String* s) { return s->l.isLong == 0 ? s->s.data : s->l.data; }

/* string(const char*) */
static inline void strCopyN(String* s, const char* const& p, u32 n) {
    fn_80024EFC(s, n);
    fn_800250B0(s, 0, 0, p, p + n, FwdTag());
}
static inline void strCopy(String* s, const char* const& p) { strCopyN(s, p, strlen(p)); }
static inline void strInit(String* s, const char* const& p) {
    s->w[0] = 0;
    s->w[1] = 0;
    s->w[2] = 0;
    strCopy(s, p);
}
/* operator+=(const char*) */
static inline void strReplace(String* s, u32 pos, u32 n, const char* const& p) {
    fn_800250B0(s, pos, n, p, p + strlen(p), FwdTag());
}
static inline void strAppend(String* s, const char* const& p) { strReplace(s, strSize(s), 0, p); }
static inline void strAdd(String* s, const char* const& p) { strAppend(s, p); }

/* Frees the node if the construction of its value does not finish. */
template <class L, class N> struct NodeGuard {
    L* list;
    N* node;
    ~NodeGuard() { if (node != NULL) fn_80079210(node); }
};
#if !TARGET_PC
/* MWCC emits an out-of-line weak copy of the guard destructor even when every use is inlined, with the
   force_active flag of the place it is instantiated; instantiated here under force_active off, the link strips it
   (as in rI fn_80223708.cpp). */
#pragma push
#pragma force_active off
template struct NodeGuard<ListNode*, ListNode>;
#pragma pop
#endif

static inline ListNode* nodeAlloc(void) {
    ListNode* n = (ListNode*)fn_80079150(sizeof(ListNode));
    if (n == NULL) {
        fn_80290B48(__files + 0xA0, lbl_80389464);
        fn_80291BD0();
    }
    return n;
}
static inline ListNode* listTail(ItemList* l) { return (ListNode*)&l->prev; }
static inline ListNode* listEnd(ItemList* l) { return listTail(l); }
static inline void construct(Item** p, Item* const& x) { if (p != NULL) *p = x; }
static inline void listPushBack(ItemList* l, Item* const& x) {
    ListNode* end = listEnd(l);
    ListNode* n = nodeAlloc();
    NodeGuard<ListNode*, ListNode> guard;
    guard.list = &l->prev;
    guard.node = n;
    construct(&guard.node->val, x);
    guard.node = NULL;
    end->prev->next = n;
    n->prev = end->prev;
    end->prev = n;
    n->next = end;
    l->size++;
}
static inline void listPopBack(ItemList* l) {
    ListNode* n = l->prev;
    n->prev->next = n->next;
    n->next->prev = n->prev;
    fn_80079210(n);
    l->size--;
}

static inline const char* nameOf(NamedThing* t) { return t->name; }
static inline Item* newItem(int i, void* info) { return new ConvItem(i, info); }

#pragma use_lmw_stmw on
extern "C" void fn_8024044C(ListWin* w) {
    s16 cur = w->cursor;
    while (w->items.size != 0) {
        delete w->items.prev->val;
        listPopBack(&w->items);
    }
    int count = fn_800A06F8();
    for (int i = 0; i < count; i++) {
        if (fn_800A07B8(i) != 0 || fn_800A08F0(i) != 0) {
            NamedThing* chapter = fn_8006074C(lbl_803CAB38);
            const char* entry = fn_800A074C(i);
            String s;
            strInit(&s, lbl_80372780 + 0x2D);
            strAdd(&s, nameOf(chapter));
            strAdd(&s, lbl_80372780 + 0x3D);
            strAdd(&s, entry);
            Item* item = newItem(i, fn_80076F54(strData(&s)));
            listPushBack(&w->items, item);
            if (s.l.isLong) fn_80079210(s.l.data);
        }
    }
    fn_8024076C(w, cur);
}
