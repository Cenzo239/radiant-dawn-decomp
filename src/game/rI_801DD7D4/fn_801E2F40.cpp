/* fn_801E2F40. Proposed name: Group::AddChild(child). If the child is not yet in the group's list
 * (+0x40, size + sentinel), sets child->parent, appends it (12-byte node, guarded), takes a
 * reference (rc++), and converts the child's offset (+0x1A) so its absolute position stays put:
 * child->ofs = parent->pos + parent->ofs - child->pos.
 * ptAdd is an inline copy of fn_801E32C8 (Pu + Pt).
 */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off
template <class L, class N> struct Gd { L* list; N* node; ~Gd() { if (node != NULL) fn_80079210(node); } };
static inline void rPush(RList* l, LNode* const& e, RObj* c) {
    LNode* n = nodeAlloc();
    Gd<RList, LNode> g;
    g.list = (RList*)&l->prev;
    g.node = n;
    {
        RObj** p = &g.node->val;
        if (p != NULL) {
            *p = c;
        }
    }
    g.node = NULL;
    e->prev->next = n;
    n->prev = e->prev;
    e->prev = n;
    n->next = e;
    l->size++;
}
struct Pt { s16 x, y; };
struct Pu { u16 x, y; };
/* inline copy of fn_801E32C8 (Pu + Pt) */
static inline Pu ptAdd(const Pu& a, const Pt& b) { Pu r = a; r.x = (s16)r.x + b.x; r.y = (s16)r.y + b.y; return r; }
typedef struct WC { void* vt; int rc; u8 p8[2]; Pu pos; u8 pe[0x1a - 0xe]; Pt ofs; u8 p1e[0x3c - 0x1e]; struct WC* parent; RList l40; } WC;
static inline void setOfs(WC* c, const Pu& r) {
    Pu t = r;
    c->ofs.x = (s16)t.x;
    c->ofs.y = (s16)t.y;
}
extern "C" {

#if !TARGET_PC /* the port takes the data objects from the dtk split */
void fn_80024D60(void); void fn_801D5884(void); void fn_801D588C(void); void fn_801E2424(void);
void fn_801E2924(void); void fn_801E2DF0(void); void fn_801E2DF4(void); void fn_801E2DF8(void);
void fn_801E2DFC(void); void fn_801E2E00(void); void fn_801E30C8(void); void fn_801E31D4(void);
/* virtual tables of the widget with a child list (WgList in wg_list.h; this file adds the children) and of its base, the
   widget itself (HbWidget in hb_widget.h) */
void* lbl_8038CAF0[11] = {
    0, 0, (void*)fn_801E2E00, (void*)fn_801E30C8, (void*)fn_801E31D4, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801E2DF0, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC,
};
void* lbl_8038CB1C[11] = {
    0, 0, (void*)fn_80024D60, (void*)fn_801D588C, (void*)fn_801D5884, (void*)fn_801E2424, (void*)fn_801E2924,
    (void*)fn_801E2DF0, (void*)fn_801E2DF4, (void*)fn_801E2DF8, (void*)fn_801E2DFC,
};
#endif
/* the widget base class's four empty virtual functions (drawing hooks at +0x1C..+0x28) */
void fn_801E2DF0(void) {}
void fn_801E2DF4(void) {}
void fn_801E2DF8(void) {}
void fn_801E2DFC(void) {}

void fn_801E2F40(WC* o, WC* c) {
    if (c != NULL) {
        if (listFind(&o->l40, (RObj*)c) == (LNode*)&o->l40.prev) {
            c->parent = o;
            rPush(&o->l40, (LNode*)&o->l40.prev, (RObj*)c);
            if (c != NULL) {
                c->rc++;
            }
            WC* p = c->parent;
            if (p != NULL) {
                Pu r = ptAdd(p->pos, p->ofs);
                r.x = (s16)r.x - ((Pt*)&c->pos)->x;
                r.y = (s16)r.y - ((Pt*)&c->pos)->y;
                setOfs(c, r);
            }
        }
    }
}

}
