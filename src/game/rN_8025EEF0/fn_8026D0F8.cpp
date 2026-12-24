/* Support bonuses: preloads three resources and applies every pair's support level. */
#include "game/rN_8025EEF0/calls.h"

#pragma use_lmw_stmw on

extern "C" {

extern char lbl_8037336C[];
void fn_80105260(void* a, const char* s);
struct NamePair { const char* a; const char* b; };
extern NamePair lbl_803922E8[];
struct PairHdr { u8 pad[4]; int n; };
struct PairTbl { PairHdr* h; u8* items; };

static inline const char* pairName(NamePair* t) {
    if (t->b != 0) {
        return t->b;
    }
    return t->a;
}

static inline u8* findEntry(PairTbl* p, int id) {
    int i;
    for (i = 0; i < p->h->n; i++) {
        u8* e = p->items + i * 0x24;
        if (*(s8*)e == id) {
            return e;
        }
    }
    return 0;
}

void* fn_8010599C(int a);
void fn_80105704(void* a);
extern int lbl_804CB80C;
extern int lbl_804CB800;
int fn_80290D04(char* b, int n, const char* f, ...);
void fn_802452B4(u8* s, const char* b);
void* fn_8010B1D8(const char* s);
void fn_80119BB4(void* a, void* b, int c);
void fn_801130D4(void* a, void* b, int c, int d);

static inline void dispName(const char*& r, const char* s) {
    int i;
    for (i = 0; i < 0x47; i++) {
        if (fn_80291188(s, lbl_803922E8[i].a) == 0) {
            NamePair* t = &lbl_803922E8[i];
            r = pairName(t);
            return;
        }
    }
    r = 0;
}

void fn_8026D0F8(PairTbl* p) {
    /*P*/
    void* v;
    u8* e;
    int flag;
    int off;
    int n;
    u8* q;
    const char* a;
    const char* b;
    int cnt;
    const char* name;
    u32 w;
    const char* other;
    int i;
    int j;
    void* u1;
    void* u2;
/*E*/
    char buf88[0x40];
    char buf48[0x40];
    char buf8[0x40];
    v = fn_8010599C(3);
    fn_80105704(v);
    n = *(int*)p->h;
    { for (int i0 = 0; i0 < n; i0++) {
        fn_80105260(v, lbl_8037336C + 0x38);
    } }
    lbl_804CB80C = 0;
    lbl_804CB800 = 0;
    cnt = p->h->n;
    for (i = 0, off = 0; i < cnt; off += 0x24, i++) {
        e = p->items + off;
        name = lbl_803922E8[*(s8*)e].a;
        w = *(u32*)name;
        for (j = 0; j < 8; j++) {
            u8* o;
            q = e + j;
            if (q[0x1C] != 0 && q[0x14] != 0) {
                o = findEntry(p, q[0x14]);
                if (o != 0) {
                    other = lbl_803922E8[*(s8*)o].a;
                    if (w <= *(u32*)other) {
                        if (q[0x1C] >= 1) {
                            fn_80290D04(buf88, 0x40, lbl_8037336C + 0x41, name, other);
                            fn_802452B4(fn_8024BC94(), buf88);
                        }
                        if (q[0x1C] >= 2) {
                            fn_80290D04(buf88, 0x40, lbl_8037336C + 0x4F, name, other);
                            fn_802452B4(fn_8024BC94(), buf88);
                        }
                        if (q[0x1C] >= 3) {
                            fn_80290D04(buf88, 0x40, lbl_8037336C + 0x5D, name, other);
                            fn_802452B4(fn_8024BC94(), buf88);
                        }
                        flag = 1;
                        if (fn_80291188(name, lbl_8037336C + 0x6B) != 0 && fn_80291188(other, lbl_8037336C + 0x6B) != 0) {
                            flag = 0;
                        }
                        dispName(a, name);
                        dispName(b, other);
                        if (a != 0 && b != 0) {
                            fn_80290D04(buf48, 0x40, lbl_8037336C + 0x71, a);
                            fn_80290D04(buf8, 0x40, lbl_8037336C + 0x71, b);
                            u1 = fn_8010B1D8(buf48);
                            u2 = fn_8010B1D8(buf8);
                            if (u1 != 0 && u2 != 0) {
                                fn_80119BB4(u1, u2, (s8)q[0x1C]);
                                if (flag == 0 && q[0x1C] >= 3) {
                                    fn_801130D4(u1, u2, 1, 5);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

}
