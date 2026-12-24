/* Proc owning a vector of 8-byte items: create and clear its fields, with vector::reserve(0x50) inlined */
#include "game/rN_8025EEF0/unit_ranking.h"

struct Item8 { int a; int b; };
struct W2a { int w[2]; };
struct VecI { Item8* data; int size; u32 cap; };

extern "C" {

extern void* lbl_80392C90[28];  /* the script (fn_80283BC8.cpp) */

static inline void vecClear(VecI* v) { int n = ((u8*)v->data + v->size) - (u8*)v->data; v->size -= n; }

static inline void vecDtor(VecI* v) {
    if (v->data != 0) {
        vecClear(v);
        fn_80079210(v->data);
    }
}

static inline void swapI(int& a, int& b) { int t = a; a = b; b = t; }

static inline void reserve(VecI* v) {
    if (v->cap < 0x50) {
        /*P*/
        VecI t;
        Item8* s;
        Item8* d;
        Item8* e;
        Item8* m;
/*E*/
        t.data = 0;
        t.size = 0;
        t.cap = 0;
        m = (Item8*)unitRankAlloc(0x50);
        t.data = m;
        t.cap = 0x50;
        e = v->data + v->size;
        d = m + t.size;
        s = v->data;
        for (; s < e; s++, d++) {
            if (d != 0) {
                *(W2a*)d = *(const W2a*)s;
            }
            t.size++;
        }
        v->size = 0;
        swapI(*(int*)&v->cap, *(int*)&t.cap);
        swapI(*(int*)&v->data, *(int*)&t.data);
        swapI(v->size, t.size);
        vecDtor(&t);
    }
}

struct Obj87 {
    u8 pad[0x30];
    u8 m30; u8 pad31;
    s16 m32;
    u8 m34;
    u8 pad35[0xF];
    int m44;
    s16 m48;
    u8 m4A;
    u8 m4B;
    s16 m4C;
    u8 m4E; u8 pad4F;
    s16 m50;
    s16 m52;
    s16 m54, m56, m58, m5A, m5C, m5E, m60, m62, m64;
    u8 pad66[4];
    s16 m6A;
    VecI v;
    u8 m78;
    u8 m79;
};

void fn_80287188(void* parent) {
    Obj87* p = (Obj87*)fn_80081194(lbl_80392C90, parent);
    if (p != 0) {
        p->m30 = 0;
        p->m32 = 0;
        p->m34 = 0;
        p->m44 = 0x1A4;
        p->m48 = 0x1E;
        p->m4A = 0;
        p->m4B = 1;
        p->m4C = 0x1E;
        p->m4E = 0;
        p->m50 = 0xFF;
        p->m52 = 0xFE;
        p->m6A = 0;
        p->v.data = 0;
        p->v.size = 0;
        p->v.cap = 0;
        p->m78 = 0;
        p->m79 = 0;
        reserve(&p->v);
        p->m54 = 0;
        p->m56 = 0;
        p->m58 = 0;
        p->m5A = 0;
        p->m5C = 0;
        p->m5E = 0;
        p->m60 = 0;
        p->m62 = 0;
        p->m64 = 0;
    }
}

}
