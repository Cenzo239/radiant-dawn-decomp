/* The face process and the processes under it: mouth, eyes, fader. Their scripts stand in front of the first function of
   each process; their names are .rodata, only "E_Face" is short enough for .sdata2 (0x804CD580), where it sits in the
   literal pool between the floats of fn_800C4EDC and of fn_800C5D90. Types and variables: face.h.
   (fn_800C4A58 is in fn_800C3CF0.cpp, with the other users of the string pool.) */
#include "game/rG_800A3D88/face.h"

#pragma auto_inline off
#pragma readonly_strings on

extern "C" {

void fn_800C7B18(const char*, int);
void fn_800C7B50(const char*);
void* fn_800C79A0(const char*, FaceRec*);
void fn_800C7A98(const char*);
void fn_800C4EDC(Face*, int, int, int, int, f32);
void fn_800C6634(FaceAnim*, int, int);
void fn_80083DC4(void*, int);
void fn_80083B78(void*);
u32 fn_80089ED0();
f32 fn_8017F68C(int, f32, f32, f32, f32);
void* fn_800811E4(void*, void*);
void fn_80081A90(void*);
void fn_80083E10(void*, void (*)(void*));

void fn_800C5D3C(Face* f);
void fn_800C5D4C(Face* f);
void fn_800C5D58(Face* f);
void fn_800C5D90(Face* f);
void fn_800C5E44(Face* f);

/* Process scripts, run by rJ_800799AC/fn_8008580C.cpp. The upper half of a command word is its argument:
   0x2003 name, 0x1001 label, 0x2004 callback at the end, 0x200F call, 0x201A call every frame until a jump or a break,
   0x100A wait a frame, 0x2015 wait until the function returns nonzero, 0x100B stop here, 0 end. */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
void* lbl_803827A8[6] = {
    (void*)0x2003, (void*)"E_FaceNull",
    (void*)0x2004, (void*)fn_800C5E44,
    (void*)0x100B,
    0,
};
void* lbl_803827C0[14] = {
    (void*)0x2003, (void*)"E_Face",
    (void*)0x2004, (void*)fn_800C5E44,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800C5D3C,
    (void*)0x2015, (void*)fn_800C5D4C,
    (void*)0x200F, (void*)fn_800C5D58,
    (void*)0x201A, (void*)fn_800C5D90,
    0,
};
#endif

void fn_800C5D3C(Face* f) {
    fn_800C7B18(f->m34->name, 0);
}

void fn_800C5D4C(Face* f) {
    fn_800C7B50(f->m34->name);
}

void fn_800C5D58(Face* f) {
    f->m30 = fn_800C79A0(f->m34->name, f->m34);
}

void fn_800C5D90(Face* f) {
    f32 s = f->m34->m25 / 255.0f;
    u32 fl = f->flags;
    if (fl & 0x80) {
        s += f->m40;
    }
    if (fl & 0x20000) {
        s -= 1.0f;
    }
    if (fl & 0x40000) {
        s += 1.0f;
    }
    fn_800C4EDC(f, (int)f->x, (int)f->y, f->m42, 1, s);
}

void fn_800C5E44(Face* f) {
    const char* r = f->m34->name;
    if (f->m30 != NULL) {
        fn_800C7A98(r);
        f->m30 = NULL;
    }
    lbl_803E50D0[f->m40] = NULL;
}

void fn_800C63F0(Face* f, u32 m) {
    FaceAnim* a = f->m4c;
    if (a != NULL) {
        f->flags &= ~0x38;
        if (a->m36 != -1) {
            a->m36 = 1;
        }
        f->flags |= m;
    }
}

void fn_800C642C(Face* f) {
    FaceAnim* a = f->m4c;
    if (a != NULL) {
        f->flags &= ~0x38;
        a->m36 = 1;
    }
}

void fn_800C6450(FaceAnim* a);
void fn_800C6468(FaceAnim* a);
#if !TARGET_PC
void* lbl_803827F8[7] = {
    (void*)0x2003, (void*)"E_FacePakCtrl",
    (void*)0x200F, (void*)fn_800C6450,
    (void*)0x201A, (void*)fn_800C6468,
    0,
};
#endif

void fn_800C6450(FaceAnim* a) {
    Face* x = a->m18;
    a->m36 = 1;
    a->m30 = x;
    a->m34 = 1;
}

void fn_800C67F8(FaceAnim* a);
void fn_800C6ADC(FaceAnim* a);
void fn_800C6BD8(FaceAnim* a);
void fn_800C6C58(FaceAnim* a);
void fn_800C6CE4(FaceAnim* a);
void fn_800C6D40(FaceAnim* a);
void fn_800C6D9C(FaceAnim* a);
void fn_800C6DF8(FaceAnim* a);
void fn_800C6E78(FaceAnim* a);
void fn_800C6F04(FaceAnim* a);
void fn_800C6F84(FaceAnim* a);
#if !TARGET_PC
/* The labels are the values of FaceAnim::m36: 1 eyes open, 2 blink, 3 closed, 4 half closed, 5 open and still,
   6 and 7 wink with the one or the other eye. */
void* lbl_80382814[33] = {
    (void*)0x2003, (void*)"E_FaceEyeCtrl",
    (void*)0x1001,
    (void*)0x200F, (void*)fn_800C67F8,
    (void*)0x00011001,
    (void*)0x201A, (void*)fn_800C6ADC,
    (void*)0x00021001,
    (void*)0x201A, (void*)fn_800C6BD8,
    (void*)0x201A, (void*)fn_800C6C58,
    (void*)0x00031001,
    (void*)0x201A, (void*)fn_800C6CE4,
    (void*)0x00041001,
    (void*)0x201A, (void*)fn_800C6D40,
    (void*)0x00051001,
    (void*)0x201A, (void*)fn_800C6D9C,
    (void*)0x00061001,
    (void*)0x201A, (void*)fn_800C6DF8,
    (void*)0x201A, (void*)fn_800C6E78,
    (void*)0x00071001,
    (void*)0x201A, (void*)fn_800C6F04,
    (void*)0x201A, (void*)fn_800C6F84,
    0,
};
#endif

void fn_800C660C(Face* f, s16 x, s16 y) {
    FaceAnim* a = f->m50;
    if (a != NULL) {
        if (x > 0) {
            a->m34 = x;
        }
        if (y > 0) {
            a->m36 = y;
        }
    }
}

void fn_800C6ADC(FaceAnim* a) {
    fn_800C6634(a, 0, 0);
    fn_800C6634(a, 1, 0);
    if (a->m36 != 1) {
        fn_80083DC4(a, (u8)a->m36);
        return;
    }
    if (--a->m38 < 0) {
        int r = fn_80089ED0() >> 16;
        switch (a->m34) {
        case 3:
            r = (r >> 7) + 0x12C;
            break;
        case 1:
            r = (r >> 7) + 0x3C;
            break;
        case 2:
            r = (r >> 10) + 1;
            break;
        case 4:
            r = 1;
            break;
        case 5:
            r = 0x7FFFFFFF;
            break;
        default:
            r = 1;
            break;
        }
        a->m38 = r;
        a->m36 = 2;
        fn_80083DC4(a, 2);
    }
}

#define STEP_HEAD(a, m0, m1, want, onMismatch)  \
    fn_800C6634(a, 0, m0);                      \
    fn_800C6634(a, 1, m1);                      \
    if (a->m36 != want) {                       \
        fn_80083DC4(a, (u8)a->m36);             \
    }

void fn_800C6BD8(FaceAnim* a) {
    fn_800C6634(a, 0, 2);
    fn_800C6634(a, 1, 2);
    if (a->m36 != 2) {
        fn_80083DC4(a, (u8)a->m36);
    } else if (a->e[0].a == 2 && a->e[1].a == 2) {
        fn_80083B78(a);
    }
}

void fn_800C6C58(FaceAnim* a) {
    fn_800C6634(a, 0, 0);
    fn_800C6634(a, 1, 0);
    if (a->m36 != 2) {
        fn_80083DC4(a, (u8)a->m36);
    } else if (a->e[0].a == 0 && a->e[1].a == 0) {
        a->m36 = 1;
        fn_80083DC4(a, 1);
    }
}

void fn_800C6CE4(FaceAnim* a) {
    fn_800C6634(a, 0, 2);
    fn_800C6634(a, 1, 2);
    if (a->m36 != 3) {
        fn_80083DC4(a, (u8)a->m36);
    }
}

void fn_800C6D40(FaceAnim* a) {
    fn_800C6634(a, 0, 1);
    fn_800C6634(a, 1, 1);
    if (a->m36 != 4) {
        fn_80083DC4(a, (u8)a->m36);
    }
}

void fn_800C6D9C(FaceAnim* a) {
    fn_800C6634(a, 0, 0);
    fn_800C6634(a, 1, 0);
    if (a->m36 != 5) {
        fn_80083DC4(a, (u8)a->m36);
    }
}

void fn_800C6DF8(FaceAnim* a) {
    fn_800C6634(a, 0, 2);
    fn_800C6634(a, 1, 0);
    if (a->m36 != 6) {
        fn_80083DC4(a, (u8)a->m36);
    } else if (a->e[0].a == 2 && a->e[1].a == 0) {
        fn_80083B78(a);
    }
}

void fn_800C6E78(FaceAnim* a) {
    fn_800C6634(a, 0, 0);
    fn_800C6634(a, 1, 0);
    if (a->m36 != 6) {
        fn_80083DC4(a, (u8)a->m36);
    } else if (a->e[0].a == 0 && a->e[1].a == 0) {
        a->m36 = 1;
        fn_80083DC4(a, 1);
    }
}

void fn_800C6F04(FaceAnim* a) {
    fn_800C6634(a, 0, 0);
    fn_800C6634(a, 1, 2);
    if (a->m36 != 7) {
        fn_80083DC4(a, (u8)a->m36);
    } else if (a->e[0].a == 0 && a->e[1].a == 2) {
        fn_80083B78(a);
    }
}

void fn_800C6F84(FaceAnim* a) {
    fn_800C6634(a, 0, 0);
    fn_800C6634(a, 1, 0);
    if (a->m36 != 7) {
        fn_80083DC4(a, (u8)a->m36);
    } else if (a->e[0].a == 0 && a->e[1].a == 0) {
        a->m36 = 1;
        fn_80083DC4(a, 1);
    }
}

struct AlphaP {
    u8 pad[0x28];
    s16 m28;
    u8 pad2a[6];
    Face* face;
    int t, n, from, to;
};

void fn_800C7010(AlphaP* p);
#if !TARGET_PC
void* lbl_80382898[5] = {
    (void*)0x2003, (void*)"E_FaceFader",
    (void*)0x201A, (void*)fn_800C7010,
    0,
};
#endif

void fn_800C7010(AlphaP* p) {
    Face* f;
    p->t = p->t + 1;
    int v = fn_8017F68C(0, p->from, p->to, p->t, p->n);
    f = p->face;
    f->m42 = v;
}

void fn_800C70BC(Face* f, void* parent) {
    AlphaP* p = (AlphaP*)fn_800811E4(lbl_80382898, parent);
    p->face = f;
    p->t = 0;
    p->n = 8;
    p->m28 = 8;
    p->from = 0;
    p->to = 0xFF;
}

void fn_800C7114(Face* f, void* parent) {
    AlphaP* p = (AlphaP*)fn_800811E4(lbl_80382898, parent);
    p->face = f;
    p->t = 0;
    p->n = 8;
    p->m28 = 8;
    p->from = f->m42;
    p->to = 0;
}

void fn_800C716C(AlphaP* h) {
    if (h->face != NULL) {
        Face** p = &lbl_803E50D0[h->face->m40];
        if (*p != NULL) {
            fn_80081A90(*p);
        }
        *p = NULL;
    }
}

void fn_800C71CC(Face* f, void* parent) {
    AlphaP* p = (AlphaP*)fn_800811E4(lbl_80382898, parent);
    p->face = f;
    p->t = 0;
    p->n = 8;
    p->m28 = 8;
    p->from = f->m42;
    p->to = 0;
    fn_80083E10(p, (void (*)(void*))fn_800C716C);
}

/* The fade-in and fade-out processes (fn_800C725C.cpp) */
struct FadeP {
    u8 pad[0x60];
    int idx;
    int n;
    int t;
    int from;
};

void fn_800C7230(FadeP* p) {
    Face* o = lbl_803E50D0[p->idx];
    if (o != NULL) {
        p->t = 0;
        o->m42 = 0;
    }
}

} // extern "C"
