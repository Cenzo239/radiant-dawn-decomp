/* Table of names (0x80076C28..0x80077348): the symbols of all loaded data files, by hash. fn_80075874 adds the symbols of a
 * file and fn_80075AC0 takes them out again; fn_80076F54 and fn_80077064 look a name up.
 * fn_80076D48: exact (round m23). Adds a name/data pair. Lever: the hash loop is an inline `Hash37(const char* p)`
 * iterating on its own parameter p; the dead 31-hash the original also computes lives in the second field of a 2-member
 * struct (HK hk; hk.g), which CW keeps in a register. Written in the caller with a `p = name` copy, p and g swap registers. */
#include "game/rO_80065D64/types.h"
#include "game/rJ_800799AC/lock.h"
#pragma auto_inline off

struct Node {
    Node* next;
    u32 hash;
    const char* name;
    void* data;
};

struct NameTab {
    int n;        /* number of names */
    void* heap;   /* 4: unit heap of the nodes */
    void* mem;    /* 8: the nodes, 0x4000 */
    Node* b[0x7EB]; /* C: chains, by the 37-hash of the name */
};

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern NameTab lbl_803CB870;
extern LockRaw lbl_803CD828;
#else
/* Class table of the lock class (lock.h), weak because all its functions are inline; other units name it too */
__declspec(weak) LockVt lbl_80380888 = { 0, 0, fn_80077340, fn_80077310, fn_80077308 };

NameTab lbl_803CB870;
LockRaw lbl_803CD828; /* held during every access to the table; fn_800772EC constructs it */
#endif
#define LOCK ((Lock*)&lbl_803CD828)
extern u32 fn_8030EC9C(int, int, int);
extern void* fn_80079940(u32, int);
extern void fn_8017F44C(void*, int, u32);
extern void* fn_8030EA0C(void*, u32, int, int, int);
extern Node* fn_8030EB98(void*);
extern void fn_8030EC2C(void*, Node*);

void fn_80076C28(void) {
    lbl_803CB870.n = 0;
    int i;
    for (i = 0; i < 0x7EB; i++) {
        lbl_803CB870.b[i] = 0;
    }
#if TARGET_PC
    /* the unit size is sizeof(Node): 0x10 on the Wii, 0x20 with 64-bit pointers */
    u32 sz = fn_8030EC9C(sizeof(Node), 0x4000, 4);
    void* m = fn_80079940(sz, 0x40);
    fn_8017F44C(m, 0, sz);
    lbl_803CB870.mem = (u8*)m + (sz - 0x40000);
    lbl_803CB870.heap = fn_8030EA0C(m, sz, sizeof(Node), 4, 4);
#else
    u32 sz = fn_8030EC9C(0x10, 0x4000, 4);
    void* m = fn_80079940(sz, 0x40);
    fn_8017F44C(m, 0, sz);
    lbl_803CB870.mem = (u8*)m + (sz - 0x40000);
    lbl_803CB870.heap = fn_8030EA0C(m, sz, 0x10, 4, 4);
#endif
}

u32 fn_80076D18(const char* s) {
    u32 h = 0;
    while (*s) {
        h = *s++ + h * 37;
    }
    return h;
}

#pragma push
#pragma use_lmw_stmw on
static inline u32 Hash31(const char* s0) {
    const char* s = s0;
    u32 k;
    k = 0;
    while (*s) {
        k = *s++ + k * 31;
    }
    return k;
}

static inline Node* NewNode(const char* name, void* data) {
    LOCK->lock();
    Node* n = fn_8030EB98(lbl_803CB870.heap);
    lbl_803CB870.n++;
    LOCK->unlock();
    n->next = 0;
    n->hash = Hash31(name);
    n->name = name;
    n->data = data;
    return n;
}

struct HK { u32 h; u32 g; };

static inline u32 Hash37(const char* p) {
    u32 h;
    HK hk;
    h = 0;
    hk.g = 0;
    while (*p) {
        h = *p + h * 37;
        hk.g = *p + hk.g * 31;
        p++;
    }
    return h;
}

void fn_80076D48(const char* name, void* data) {
    u32 h;
    Lock* l;
    Node** b;
    Node* q;
    h = Hash37(name);
    l = LOCK;
    l->lock();
    b = &lbl_803CB870.b[h % 0x7EB];
    q = *b;
    if (q == 0) {
        *b = NewNode(name, data);
    } else {
        Node* t = 0;
        while (q != 0) {
            t = q;
            q = q->next;
        }
        t->next = NewNode(name, data);
    }
    l->unlock();
}
#pragma pop

void* fn_80076F54(const char* s) {
    u32 g;
    void* r;
    Lock* l;
    u32 h;
    if (s == 0) {
        return 0;
    }
    h = 0;
    g = 0;
    while (*s) {
        h = *s + h * 37;
        g = *s + g * 31;
        s++;
    }
    r = 0;
    l = LOCK;
    l->lock();
    Node* n;
    for (n = lbl_803CB870.b[h % 0x7EB]; n != 0; n = n->next) {
        if (g == n->hash) {
            r = n->data;
        }
    }
    l->unlock();
    return r;
}

void* fn_80077064(const char* s) {
    u32 g;
    u32 h;
    Lock* l;
    void* r;
    if (s == 0) {
        r = 0;
    } else {
        h = 0;
        g = 0;
        while (*s) {
            h = *s + h * 37;
            g = *s + g * 31;
        s++;
        }
        r = 0;
        l = LOCK;
        l->lock();
        Node* n;
        for (n = lbl_803CB870.b[h % 0x7EB]; n != 0; n = n->next) {
            if (g == n->hash) {
                r = n->data;
            }
        }
        l->unlock();
    }
    return r;
}

#pragma push
#pragma use_lmw_stmw on
int fn_80077174(const char* s) {
    u32 g;
    int r;
    Lock* l;
    u32 h;
    Node* n;
    h = 0;
    g = 0;
    while (*s) {
        h = *s + h * 37;
        g = *s + g * 31;
        s++;
    }
    r = 0;
    l = LOCK;
    l->lock();
    Node** b = &lbl_803CB870.b[h % 0x7EB];
    Node* first = *b;
    for (n = first; n != 0; n = n->next) {
        if (g == n->hash) {
            if (first == n) {
                *b = n->next;
                r = 1;
            } else {
                Node* q = first;
                while (q->next != n) {
                    q = q->next;
                }
                q->next = n->next;
                r = 1;
            }
            n->name = 0;
            LOCK->lock();
            fn_8030EC2C(lbl_803CB870.heap, n);
            lbl_803CB870.n--;
            LOCK->unlock();
            break;
        }
    }
    l->unlock();
    return r;
}
#pragma pop
}
