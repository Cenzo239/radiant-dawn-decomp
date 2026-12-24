#include "game/rG_800A3D88/types.h"

#pragma auto_inline off

extern "C" {

void fn_800AFDFC(void*);
void fn_80021FE8(int);
void fn_800E2170(void*, void*);
void fn_80078E24(void*);
int fn_80008E5C(void*, int, int);
int fn_80008E88(void*, int, int);

/* Foot of a battle character (process "E_BFootActor", script lbl_80382550 in fn_800AFC3C.cpp): start, end, frame. */
struct Anim2 {
    u8 pad[0x30];
    void* m30;
    void* m34;
    void* m38;
    f32 m3c_unused;
    f32 m40, m44, m48, m4c;
    u16 m50, m52, m54;
    s16 m56;
    void** m58;
};

void fn_800B0244(Anim2* a) {
    a->m30 = NULL;
    a->m34 = NULL;
    a->m40 = 0.0f;
    a->m44 = 0.0f;
    a->m48 = 0.0f;
    a->m50 = 0;
    a->m52 = 0;
    a->m4c = 0.0f;
    a->m56 = -1;
    a->m58 = NULL;
}

void fn_800B027C(Anim2* a) {
    if (a->m58 != NULL) {
        int i = 0;
        int off = 0;
        for (; i < a->m54; off += 0xA4, i++) {
            fn_800E2170(a->m38, (u8*)a->m58[0] + off + 8);
        }
        void** t = a->m58;
        if (t != NULL) {
            if (t != NULL) {
                fn_80078E24(t[0]);
                t[0] = NULL;
                fn_80078E24(t[1]);
                t[1] = NULL;
                fn_80078E24(t);
            }
            a->m58 = NULL;
        }
        a->m38 = NULL;
    }
}

void fn_800B033C(void* p) {
    fn_800AFDFC(p);
}

/* Draw callbacks of the models of characters and weapons, before and after a material that has flag 0x2000. */
struct Flag8 {
    u8 pad[8];
    u16 f;
};

void fn_800B053C(void* a, Flag8* b) {
    if (b->f & 0x2000) {
        fn_80021FE8(1);
    }
}

void fn_800B0554(void* a, Flag8* b) {
    if (b->f & 0x2000) {
        fn_80021FE8(0);
    }
}

struct Mdl {
    u32 flags;
    u8 pad[0x54];
    f32 m58;
};

struct Chr {
    u8 pad[0x30];
    Mdl* m;
};

void fn_800B0BF4(Chr* c, int on) {
    Mdl* m = c->m;
    if (m != NULL) {
        if (on) {
            m->flags |= 8;
            return;
        }
        m->flags &= ~8;
    }
}

BOOL fn_800B0C28(Chr* c) {
    Mdl* m = c->m;
    if (m == NULL) {
        return 0;
    }
    if (!(m->flags & 8)) {
        return 0;
    }
    int f = m->m58;
    int a = fn_80008E5C(m, f, 3);
    int b = fn_80008E88(c->m, f, 4);
    if (a < 0) {
        return 0;
    }
    return b >= 0;
}

} // extern "C"
