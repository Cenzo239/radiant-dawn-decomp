#include "game/rS_8023FD30/types.h"
class Deletable {
public:
    virtual void destroy(int);
};
struct LNode {
    LNode* prev;
    LNode* next;
    Deletable* val;
};
struct ListW {
    void* vt;
    u8 pad04[0x6C - 4];
    s32 count;
    LNode* anchor;
    LNode* first;
};
extern "C" {
extern char lbl_80390EF4[];
void fn_80079210(void*);
void fn_801E2E00(void*, s32);

/* Destructor of the list of conversations (slot +0x08 of its class table) */
ListW* fn_80241A00(ListW* w, s32 del) {
    if (w) {
        w->vt = lbl_80390EF4;
        while (w->count != 0) {
            Deletable* d = w->anchor->val;
            if (d) {
                d->destroy(1);
            }
            LNode* n = w->anchor;
            n->prev->next = n->next;
            n->next->prev = n->prev;
            fn_80079210(n);
            w->count--;
        }
        if (&w->count) {
            if (&w->count) {
                if (&w->count) {
                    LNode* e = (LNode*)&w->anchor;
                    LNode* p = w->first;
                    if (p != e) {
                        LNode* l = e->prev;
                        p->prev->next = l->next;
                        l->next->prev = p->prev;
                        while (p != e) {
                            LNode* n = p;
                            p = p->next;
                            fn_80079210(n);
                            w->count--;
                        }
                    }
                }
            }
        }
        fn_801E2E00(w, 0);
        if (del > 0) {
            fn_80079210(w);
        }
    }
    return w;
}
}
