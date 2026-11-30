/* fn_80087F78: script command "end all of a class". Ends every live process whose script
 * matches the argument (Proc_End inlined to its fixed depth: unlink, mark, cleanup, free).
 * Lever (round m36): the two outer free layers as macros expanded in the loop inline
 * (X_fr2/X_fr1_xs), so their interrupt-level locals become the loop inline's own locals,
 * coloured in reverse declaration order before the counter i (as inline functions they were
 * deeper and coloured after i: i r27 vs r25). */
#include "game/rJ_800799AC/proc.h"
extern "C" {
extern u8 lbl_803E4E88[0x20];
extern Proc* lbl_803E4E60[10];
extern Proc** lbl_804CB5C8;
extern Proc lbl_803D9A58[0x100];
void fn_8008130C(Proc* p);
void fn_800815A8(Proc* p);
void fn_80081948(Proc* p);
}
#pragma inline_max_size(5000)
#define FREE_TAIL(q, l) if (!(q->flags & PROC_FREED)) { q->flags |= PROC_FREED; ((ProcLock*)lbl_803E4E88)->lock(); *--lbl_804CB5C8 = q; ((ProcLock*)lbl_803E4E88)->unlock(); OSRestoreInterrupts(l); }
static inline void sUnlink(Proc* p) {
    if (p->next != 0) p->next->prev = p->prev;
    if (p->prev != 0) p->prev->next = p->next;
    if ((u32)p->parent > 10) { if (p->parent->child == p) p->parent->child = p->prev; }
    else { if (lbl_803E4E60[(u32)p->parent] == p) lbl_803E4E60[(u32)p->parent] = p->prev; }
    p->next = 0; p->prev = 0;
}
static inline void mk0_s(Proc* p) { if (p->prev != 0) { fn_8008130C(p->prev); } if (p->child != 0) { fn_8008130C(p->child); } p->flags |= PROC_ENDED; }
static inline void mk1_ss(Proc* p) { if (p->prev != 0) { mk0_s(p->prev); } if (p->child != 0) { mk0_s(p->child); } p->flags |= PROC_ENDED; }
static inline void mk2_sss(Proc* p) { if (p->prev != 0) { mk1_ss(p->prev); } if (p->child != 0) { mk1_ss(p->child); } p->flags |= PROC_ENDED; }
static inline void mk3_ssss(Proc* p) { if (p->prev != 0) { mk2_sss(p->prev); } if (p->child != 0) { mk2_sss(p->child); } p->flags |= PROC_ENDED; }
static inline void cl0_s(Proc* p) { if (p->prev != 0) { fn_80081948(p->prev); } if (p->child != 0) { fn_80081948(p->child); } if (p->onEnd != 0) p->onEnd(p); p->script = 0; p->loop = 0; if (p->flags & PROC_BLOCKING) p->parent->lockCnt--; }
static inline void cl1_ss(Proc* p) { if (p->prev != 0) { cl0_s(p->prev); } if (p->child != 0) { cl0_s(p->child); } if (p->onEnd != 0) p->onEnd(p); p->script = 0; p->loop = 0; if (p->flags & PROC_BLOCKING) p->parent->lockCnt--; }
static inline void fr0_s(Proc* p) { int l_fr0_s = OSDisableInterrupts(); if (p->prev != 0) { fn_800815A8(p->prev); } if (p->child != 0) { fn_800815A8(p->child); } FREE_TAIL(p, l_fr0_s) }
#define X_fr1_xs(x) { Proc* q_fr1_xs = (x); int l_fr1_xs = OSDisableInterrupts(); if (q_fr1_xs->prev != 0) { fr0_s(q_fr1_xs->prev); } if (q_fr1_xs->child != 0) { fr0_s(q_fr1_xs->child); } FREE_TAIL(q_fr1_xs, l_fr1_xs) }
static inline void fr1_s(Proc* p) { int l_fr1_s = OSDisableInterrupts(); if (p->prev != 0) { fr0_s(p->prev); } if (p->child != 0) { fr0_s(p->child); } FREE_TAIL(p, l_fr1_s) }
static inline void fr2_sxs(Proc* p) { int l_fr2_sxs = OSDisableInterrupts(); if (p->prev != 0) { fr1_s(p->prev); } if (p->child != 0) { fr1_s(p->child); } FREE_TAIL(p, l_fr2_sxs) }

extern "C" {
#pragma use_lmw_stmw on
#define X_fr2(x) { Proc* q2 = (x); int l2 = OSDisableInterrupts(); if (q2->prev != 0) X_fr1_xs(q2->prev) if (q2->child != 0) X_fr1_xs(q2->child) FREE_TAIL(q2, l2) }
static inline void ec(void* script) { Proc* q; int i; for (i = 0; i < 0x100; i++) { q = &lbl_803D9A58[i]; if (q->script == script) { if (q != 0 && q->script != 0 && !(q->flags & PROC_ENDED)) { sUnlink(q);mk3_ssss(q);cl1_ss(q);X_fr2(q); } } } }
int fn_80087F78(Proc* p) { ec((void*)p->cur[1]); p->cur += 2; return 1; }
}
