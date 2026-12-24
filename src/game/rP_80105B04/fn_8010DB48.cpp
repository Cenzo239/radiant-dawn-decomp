#include "game/rP_80105B04/rp.h"
#include "game/rP_80105B04/u_8010B46C.h"
/* Unit-side lists (lbl_804CB814): 11 {head, tail, n} with +8 the side index. */
struct LUnit {
    u8 pad[0xE4];
    LUnit* prev;
    LUnit* next;
    void* person;
    u8 padF0[4];
    struct SideL* side;
    u8 padF8[0x108 - 0xF8];
    u64 flags;
    u8 pad110[0x3F0 - 0x110];
};
struct SideL { LUnit* head; LUnit* tail; u8 idx; };
struct Mode { u32 w; };
extern "C" {
extern LUnit* lbl_804CB810;
extern u8 lbl_803CAB38[];
void* fn_8017F37C(const char* a, void* b, const char* c);
u32 fn_8023F9F4(const void* path);
void fn_80075FB4(void* p, int k);
void fn_800763E0(void* p);
char* strcpy(char* a, const char* b);
char* fn_80291110(char* a, const char* b);
void* fn_80076F54(const char* s);
void fn_801223E0(LUnit* u, SideL* l);
Mode* fn_80060728(void* g);
void* memset(void* p, int v, u32 n);

/* Load and free one file of the map's folder, if it exists. */
static inline void Load1(void* p) {
    if (fn_8023F9F4(p) != 0x40000) fn_80075FB4(p, 0x40);
}
static inline void Free1(void* p) {
    if (fn_8023F9F4(p) != 0x40000) fn_800763E0(p);
}
void fn_8010DB48(void* a) {
    Load1(fn_8017F37C("zmap/", a, "/dispos.cmp"));
    Load1(fn_8017F37C("zmap/", a, "/dispos_c.bin"));
    Load1(fn_8017F37C("zmap/", a, "/dispos_n.bin"));
    Load1(fn_8017F37C("zmap/", a, "/dispos_h.bin"));
}
void fn_8010DC58(void* a) {
    Free1(fn_8017F37C("zmap/", a, "/dispos_h.bin"));
    Free1(fn_8017F37C("zmap/", a, "/dispos_n.bin"));
    Free1(fn_8017F37C("zmap/", a, "/dispos_c.bin"));
    Free1(fn_8017F37C("zmap/", a, "/dispos.cmp"));
}
void* fn_8010DD58(void* a, int k) {
    switch (k) {
    case 3: return fn_8017F37C("zmap/", a, "/dispos_n.bin");
    case 0: return fn_8017F37C("zmap/", a, "/dispos_n.bin");
    case 1: return fn_8017F37C("zmap/", a, "/dispos_h.bin");
    case 2: return fn_8017F37C("zmap/", a, "/dispos_h.bin");
    case 4: return fn_8017F37C("zmap/", a, "/dispos_c.bin");
    default: return fn_8017F37C("zmap/", a, "/dispos.cmp");
    }
}
/* The last name fn_8010DE10 made. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern char lbl_803EC318[0x40];
#else
char lbl_803EC318[0x40];
#endif
char* fn_8010DE10(const char* a, int k) {
    strcpy(lbl_803EC318, a);
    switch (k) {
    case 3: fn_80291110(lbl_803EC318, "_n"); break;
    case 0: fn_80291110(lbl_803EC318, "_n"); break;
    case 1: fn_80291110(lbl_803EC318, "_h"); break;
    case 2: fn_80291110(lbl_803EC318, "_h"); break;
    case 4: fn_80291110(lbl_803EC318, "_c"); break;
    }
    if (fn_80076F54(lbl_803EC318) == 0) lbl_803EC318[0] = 0;
    return lbl_803EC318;
}
static inline LUnit* UnitGet(int id) {
    u8 k = id;
    if (k) return lbl_804CB810 + (k - 1);
    return 0;
}
void fn_8010E054(SideL* l, LUnit* u);
static inline u8 Rel(u32 a, u32 b) {
    if (a == b) return 0;
    if ((fn_80060728(lbl_803CAB38)->w & 3) == 2) return 1;
    if (a == 1 || b == 1) return 1;
    return 2;
}
u8 fn_8010E314(u32 a, u32 b);
/* std::fill_n: the value goes by reference, so the compiler makes an object of the 0 and of the 1 that the calls pass
   (lbl_804CA4C0 and lbl_804CA4C4, .sdata). */
static inline void fillBytes(u8* first, int n, const int& value) { memset(first, (u8)value, n); }
void fn_8010E41C(u8* t, int mode) {
    u8 side;
    fillBytes(t, 0xB, 0);
    side = lbl_803CAB38[0x11];
    switch (mode) {
    case 0:
        t[side] = 1;
        break;
    case 1:
        if (Rel(side, 0) == 1) t[0] = 1;
        if (Rel(side, 1) == 1) t[1] = 1;
        if (Rel(side, 2) == 1) t[2] = 1;
        if (Rel(side, 3) == 1) t[3] = 1;
        break;
    case 2:
        if (Rel(side, 0) != 1) t[0] = 1;
        if (Rel(side, 1) != 1) t[1] = 1;
        if (Rel(side, 2) != 1) t[2] = 1;
        if (Rel(side, 3) != 1) t[3] = 1;
        break;
    case 3:
        t[0] = 1;
        t[1] = 1;
        t[2] = 1;
        t[3] = 1;
        break;
    case 4:
        t[0] = 1;
        t[5] = 1;
        break;
    case 5:
        fillBytes(t, 0xB, 1);
        break;
    }
}

static inline void SideEnter(SideL* l, LUnit* u) {
    fn_801223E0(u, l);
    switch (l->idx) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        u->flags &= ~0x18ULL;
        break;
    case 5:
        u->flags |= 0x18ULL;
        u->flags &= ~8ULL;
        break;
    case 6:
        u->flags |= 8ULL;
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        u->flags |= 0x18ULL;
        u->flags &= ~8ULL;
        break;
    }
}
void fn_8010E054(SideL* l, LUnit* u) {
    SideEnter(l, u);
    LUnit* h = l->head;
    if (h == 0) {
        l->head = u;
        l->tail = u;
    } else {
        h->prev = u;
        u->next = h;
        l->head = u;
    }
}
void fn_8010E168(SideL* l, LUnit* u) {
    SideEnter(l, u);
    LUnit* h = l->tail;
    if (h == 0) {
        l->head = u;
        l->tail = u;
    } else {
        h->next = u;
        u->prev = h;
        l->tail = u;
    }
}
void fn_8010DF24(SideL* l) {
    int i;
    l->head = 0;
    l->tail = 0;
    for (i = 1; i < 0xFF; i++) {
        LUnit* u = UnitGet(i);
        if (l->idx == u->side->idx && (u->prev || u->next)) {
            if (u->prev == 0) l->head = u;
            else if (u->next == 0) l->tail = u;
            if (l->head && l->tail) return;
        }
    }
}
extern "C" int fn_8011996C(void* a, void* b, int k);
void fn_8010E770(SideL* l) {
    LUnit* u;
    LUnit* v;
    for (u = l->head; u; u = u->next) {
        if (u->person) {
            for (v = l->head; v; v = v->next) {
                if (u != v) fn_8011996C(u, v, 0);
            }
        }
    }
}
struct RelS { u8 pad[4]; u8 a; u8 b; s8 c; s8 d; };
void fn_8010E7F4(RelS* r, int k) {
    switch (fn_80060728(lbl_803CAB38)->w & 3) {
    case 0:
    case 1:
        r->b = k;
        r->a = k == 3;
        r->c = -1;
        r->d = -1;
        break;
    case 2:
    default:
        r->b = k;
        r->a = 0;
        r->c = -1;
        r->d = -1;
        break;
    }
}
}
