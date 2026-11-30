/* fn_80085FC4: script command "end this process" (Proc_End inlined to its fixed depth:
 * unlink, mark, cleanup, free).
 * Lever (round m36): the parameter as a cast copy inside the end inline (`Proc* p = (Proc*)(void*)p0;`,
 * own-local rank instead of parameter rank, MATCHING.md m34) plus the two outer free layers
 * written in place with their interrupt levels as that inline's locals, `int l1; int l2;`
 * declared in that order (reverse declaration order colours l2 first, then l1, then p);
 * the two fr1 expansions share l1. */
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

extern "C" {
#pragma use_lmw_stmw on
#define X_fr1v(x, l) { Proc* q_fr1_xs = (x); l = OSDisableInterrupts(); if (q_fr1_xs->prev != 0) { fr0_s(q_fr1_xs->prev); } if (q_fr1_xs->child != 0) { fr0_s(q_fr1_xs->child); } FREE_TAIL(q_fr1_xs, l) }
static inline void endS(Proc* p0) { Proc* p = (Proc*)(void*)p0; int l1; int l2; if (p == 0 || p->script == 0 || (p->flags & PROC_ENDED)) return; sUnlink(p);mk3_ssss(p);cl1_ss(p);
  l2 = OSDisableInterrupts(); if (p->prev != 0) X_fr1v(p->prev, l1) if (p->child != 0) X_fr1v(p->child, l1) FREE_TAIL(p, l2) }
int fn_80085FC4(Proc* p) { endS(p); return 0; }
}
