/* The processes that fade a face in (E_FaceFadeIn), fade it out and delete it (E_FaceFadeOutDelete) and change its
   brightness (E_FaceBriInOut). Each script stands in front of the first function of its process here; the callbacks
   fn_800C7230 and fn_800C763C are in fn_800C4A58.cpp and fn_800C763C.cpp. Types and variables: face.h. */
#include "game/rG_800A3D88/face.h"

#pragma auto_inline off
#pragma readonly_strings on /* the names of the processes are .rodata */

extern "C" {

extern u32 lbl_804CB700;

f32 fn_8017F68C(int, f32, f32, f32, f32);
void fn_80083B78(void*);
void* fn_80081050(void*, void*);
void* fn_80081194(void*, void*);
void fn_80081A90(void*);

struct FadeP {
    u8 pad[0x60];
    int idx;
    int n;
    int t;
    int from;
};

void fn_800C7230(FadeP* p);
void fn_800C725C(FadeP* p);
/* Process scripts, see fn_800C4A58.cpp for the command words. */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
void* lbl_803828B0[8] = {
    (void*)0x2003, (void*)"E_FaceFadeIn",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800C7230,
    (void*)0x201A, (void*)fn_800C725C,
    0,
};
#endif

void fn_800C725C(FadeP* p) {
    Face* f = lbl_803E50D0[p->idx];
    if (f != NULL) {
        f->m42 = fn_8017F68C(0, 0.0f, 255.0f, p->t, p->n);
        if (p->n == p->t) {
            fn_80083B78(p);
        } else {
            p->t = p->t + 1;
        }
    }
}

FadeP* fn_800C7324(int idx, int n, void* parent) {
    Face* f = lbl_803E50D0[idx];
    if (f == NULL) {
        return NULL;
    }
    if (n == 0 || (lbl_804CB700 & 1)) {
        f->m42 = 0xFF;
        return NULL;
    }
    FadeP* p;
    if (parent != NULL) {
        p = (FadeP*)fn_80081050(lbl_803828B0, parent);
    } else {
        p = (FadeP*)fn_80081050(lbl_803828B0, (void*)3);
    }
    p->idx = idx;
    p->n = n;
    return p;
}

void fn_800C73D0(FadeP* p);
void fn_800C7400(FadeP* p);
void fn_800C74F0(FadeP* p);
#if !TARGET_PC
void* lbl_803828D0[10] = {
    (void*)0x2003, (void*)"E_FaceFadeOutDelete",
    (void*)0x100A,
    (void*)0x2004, (void*)fn_800C74F0,
    (void*)0x200F, (void*)fn_800C73D0,
    (void*)0x201A, (void*)fn_800C7400,
    0,
};
#endif

void fn_800C73D0(FadeP* p) {
    Face* f = lbl_803E50D0[p->idx];
    if (f != NULL) {
        p->t = 0;
        p->from = f->m42;
    }
}

void fn_800C7400(FadeP* p) {
    Face* f = lbl_803E50D0[p->idx];
    if (f != NULL) {
        if (lbl_804CB700 & 1) {
            p->t = p->n;
        }
        f->m42 = fn_8017F68C(0, p->from, 0.0f, p->t, p->n);
        if (p->n == p->t) {
            fn_80083B78(p);
        } else {
            p->t = p->t + 1;
        }
    }
}

static inline void FaceFree(Face* f) {
    if (f != NULL) {
        Face** s = &lbl_803E50D0[f->m40];
        if (*s != NULL) {
            fn_80081A90(*s);
        }
        *s = NULL;
    }
}

void fn_800C74F0(FadeP* p) {
    Face* f = lbl_803E50D0[p->idx];
    if (f != NULL) {
        FaceFree(f);
    }
}

FadeP* fn_800C755C(int idx, int n, void* parent) {
    Face* f = lbl_803E50D0[idx];
    if (f == NULL) {
        return NULL;
    }
    if (lbl_804CB700 & 1) {
        n = 0;
    }
    if (n == 0) {
        f->m42 = 0;
        FaceFree(f);
        return NULL;
    }
    FadeP* p;
    if (parent != NULL) {
        p = (FadeP*)fn_80081194(lbl_803828D0, parent);
    } else {
        p = (FadeP*)fn_80081050(lbl_803828D0, (void*)3);
    }
    p->idx = idx;
    p->n = n;
    return p;
}

struct DimP {
    u8 pad[0x30];
    int idx;
    int t;
    int n;
    int from;
    int to;
    int mode;
};

void fn_800C763C(DimP* p);
void fn_800C7680(DimP* p);
#if !TARGET_PC
void* lbl_803828F8[8] = {
    (void*)0x2003, (void*)"E_FaceBriInOut",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800C763C,
    (void*)0x201A, (void*)fn_800C7680,
    0,
};
#endif

void fn_800C7680(DimP* p) {
    Face* f = lbl_803E50D0[p->idx];
    int v = (u8)(int)fn_8017F68C(p->mode, p->from, p->to, p->t, p->n);
    if (v > 0xFF) {
        v = 0xFF;
    }
    if (v < 0) {
        v = 0;
    }
    f->m41 = v;
    if (p->t == p->n) {
        fn_80083B78(p);
    } else {
        p->t = p->t + 1;
    }
}

DimP* fn_800C777C(int idx, int to, int n, void* parent) {
    Face* f = lbl_803E50D0[idx];
    if (f == NULL) {
        return NULL;
    }
    if (lbl_804CB700 & 1) {
        n = 0;
    }
    if (n == 0) {
        if (to > 0xFF) {
            to = 0xFF;
        }
        if (to < 0) {
            to = 0;
        }
        f->m41 = to;
        return NULL;
    }
    DimP* p;
    if (parent != NULL) {
        p = (DimP*)fn_80081050(lbl_803828F8, parent);
    } else {
        p = (DimP*)fn_80081050(lbl_803828F8, (void*)3);
    }
    p->idx = idx;
    p->n = n;
    p->to = to;
    return p;
}

} // extern "C"
