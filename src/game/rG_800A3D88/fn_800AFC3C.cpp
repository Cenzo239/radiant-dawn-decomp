#include "game/rG_800A3D88/types.h"
#include "game/rG_800A3D88/u_800AF120.h"

// Foot of a battle character (process "E_BFootActor"): its script, and the pool of the ripple models that it leaves.
extern "C" {
void* fn_80078CCC(int, const char*, int);
void DCFlushRange(void*, u32);

struct PNode { PNode* next; PNode* prev; u8 mdl[0xA4 - 8]; };

/* The ripples of a foot: an array, a stack of the free ones and a list of those in use (the class of the particles in
 * rL_80133EB4/fn_8014531C.cpp). The empty file names for the allocator (.sdata 0x804CA450-0x804CA45C) are literals of
 * the inline functions below: MWCC does not pool those, it makes a writable object of each, the last one used first. */
class RipplePool {
public:
    PNode* items;  /* 0x00 */
    PNode** free0; /* 0x04: the stack, closed by NULL */
    PNode** free;  /* 0x08: its top */
    PNode* head;   /* 0x0C: first in use */
    PNode* tail;   /* 0x10: last */
    int used;      /* 0x14: how many are in use */
    int n;         /* 0x18: how many there are */

    RipplePool() {
        items = NULL;
        free0 = NULL;
        free = NULL;
        used = 0;
        head = NULL;
        tail = NULL;
    }
#if TARGET_PC
    /* Host: size_t is 64-bit */
    void* operator new(__SIZE_TYPE__ size) { return fn_80078CCC(size, "", 0); }
#else
    void* operator new(unsigned long size) { return fn_80078CCC(size, "", 0); }
#endif
};

struct EvI;
struct TrailP { u8 p[0x30]; EvI* m30; u8 p34[4]; void* m38; u8 p3c[0x4C - 0x3C]; f32 m4c; u8 p50[4]; u16 m54; u8 p56[2]; RipplePool* m58; };
void fn_800B0244(TrailP*);
void fn_800B027C(TrailP*);
void fn_800B033C(TrailP*);
#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off /* these strings are objects of their own, the short ones in .sdata2 */
#pragma readonly_strings on
/* Bones that leave marks: a character has one of these processes for each that its model has (fn_800B1120). */
const char* lbl_80382538[6] = { "lfoot", "rfoot", "lfoot2", "rfoot2", "tail", "root" };
/* Script of the process. Command words: rJ_800799AC/NOTES.md, "Script format". */
void* lbl_80382550[9] = {
    (void*)0x2003, (void*)"E_BFootActor",
    (void*)0x200F, (void*)fn_800B0244, /* clears it */
    (void*)0x2004, (void*)fn_800B027C, /* when it ends: releases the pool */
    (void*)0x201A, (void*)fn_800B033C, /* every frame */
    0,
};
#pragma pop
#endif
int fn_800AAC3C(EvI*);
f32 fn_800AAAF8(EvI*);
void* fn_800AABB4(EvI*);
void* fn_800A6578(void*, int);
#if TARGET_PC
FE10_PROTO void* fn_800E2408(p32arg);
#else
void* fn_800E2408(void*);
#endif
void fn_80006E94(void*);
void fn_80008F54(void*, int);
void fn_800E1FE0(void*, void*);
/* Makes the pool of the process and puts its model into each ripple. The order of the locals sets the saved registers.
 * In the original the first half is probably a member of the class, as in the file above; written so, two registers of
 * the loop are swapped. Not static: MWCC would pool the strings then. */
inline void MakeRipples(TrailP* t) {
    int j;
    void* m;
    int bytes;
    int fs;
    int ofs;
    RipplePool* l;
    int i;

    l = new RipplePool;
    int n = t->m54;
    t->m58 = l;
    l->n = n;
    bytes = n * sizeof(PNode);
    fs = (n + 1) * sizeof(PNode*);
    l->items = (PNode*)fn_80078CCC(bytes, "", 0);
    l->free0 = (PNode**)fn_80078CCC(fs, "", 0);
    DCFlushRange(l->items, bytes);
    DCFlushRange(l->free0, fs);
    l->used = 0;
    for (i = 0; i < l->n; i++) {
        PNode* it = l->items;
        it[i].next = NULL;
        it[i].prev = NULL;
        l->free0[i] = &l->items[i];
    }
    l->free = l->free0;
    l->free0[l->n] = NULL;
    l->head = NULL;
    l->tail = NULL;
    for (j = 0, ofs = 0; j < t->m54; ofs += sizeof(PNode), j++) {
        m = ((PNode*)((u8*)t->m58->items + ofs))->mdl;
        fn_80006E94(m);
        fn_80008F54(m, 0x96);
        fn_800E1FE0(t->m38, m);
    }
}
#pragma use_lmw_stmw on
void fn_800AFC3C(TrailP* t) {
    if (!fn_800AAC3C(t->m30)) return;
    t->m4c = fn_800AAAF8(t->m30);
    void* a = fn_800A6578(fn_800AABB4(t->m30), 4);
    if (a == NULL) return;
    void* g = fn_800E2408(a);
    t->m38 = g;
    if (g == NULL) return;
    MakeRipples(t);
}
}
