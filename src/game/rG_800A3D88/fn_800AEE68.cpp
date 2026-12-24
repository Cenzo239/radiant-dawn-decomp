/* The sky of the battle scene (one original file, 0x800AE940-0x800AF120): the process E_BSkyActor. fn_800AE940, which
 * loads a sky, is in fn_800AE940.cpp. */
#include "game/rG_800A3D88/types.h"
#include "game/rG_800A3D88/u_800AE940.h"

#pragma auto_inline off

extern "C" {

struct Vec {
    f32 x, y, z;
};

struct NameRec {
    u8 pad[4];
    const char* name;
};

int fn_800A7C28(const char*);
NameRec* fn_800A7CE8(int);
void fn_80290DDC(char*, const char*, ...);
u32 fn_8023F9F4(char*);
void fn_8023F1A0(char*, s32);
struct Cam { u8 pad[0xD4]; f32 d4; u8 pad2[4]; f32 dc; };
Cam* fn_8000F470();
void fn_8031292C(void*, f32, f32, f32);
void fn_803128AC(void*, f32, f32, f32);
void fn_80312378(void*, void*, void*);
void fn_80312344(void*, void*);
void fn_800081D4(void*);
void fn_80007C58(void*);
void fn_800180F0(void*);
void fn_8001AFE0(void*);
int fn_80007630(void*, const char*);
Vec fn_800076E8(void*, int);
void fn_80006EE0(void*);
void fn_8023F1A8(void*);
void fn_80011CBC(void (*)(void*), void*);
void fn_80081A90(void*);
void* fn_80081050(void*, void*);
void* fn_80083B84(void*);
void* fn_80010C18();
f32* fn_80010DA4(void*, int);
void fn_80312318(void*);
void fn_803134C4(Vec*, Vec*);
void fn_8031356C(Vec*, Vec*, Vec*);
f32 fn_8031354C(Vec*, Vec*);
f64 fn_80295A90(f64);
void fn_80312830(void*, Vec*, f32);
u8* fn_800080B8(u8*);
void fn_80007EE4(u8*);
void fn_8001E694(void*, void*);
void fn_8001E6D0(void*, void*);

struct Sub40 {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    Vec m34;
};

/* The process. */
struct PicP {
    u8 pad[0x30];
    u8 m30;       /* the sky is drawn */
    u8 pad31[3];
    f32 m34;      /* scale */
    void* m38;    /* its files */
    u8* m3c;      /* its model, NULL if there is no sky */
    Sub40* m40;   /* its lens flare (process E_BLensActor) */
    void* m44;
};

void fn_800AEBD4(PicP* p) {
    if (p->m3c != NULL) {
        fn_80011CBC(fn_80006EE0, p->m3c);
        if (p->m38 != NULL) {
            fn_80011CBC(fn_8023F1A8, p->m38);
        }
        p->m3c = NULL;
        p->m38 = NULL;
        if (p->m40 != NULL) {
            fn_80081A90(p->m40);
            p->m40 = NULL;
        }
    }
}

void fn_800AEC54(PicP* p) {
    Sub40* s = p->m40;
    p->m30 = 1;
    if (s != NULL) {
        s->m30 = 1;
    }
}

void fn_800AEC70(PicP* p) {
    Sub40* s = p->m40;
    p->m30 = 0;
    if (s != NULL) {
        s->m30 = 0;
    }
}

/* Turns the node of the sun to the camera. */
void fn_800AEC8C(PicP* p) {
    u8* t; int n = fn_80007630(p->m3c, "sun");
    if (n < 0) return;
    f32* cam = fn_80010DA4(fn_80010C18(), 1);
    if (cam == NULL) return;
    u8 m0[0x30]; u8 m1[0x30]; u8 m2[0x30]; u8 m3[0x30];
    fn_80312344(p->m3c + 0x10, m0);
    fn_80312318(p->m3c + 0x10);
    Vec e;
    e = fn_800076E8(p->m3c, n);
    fn_803134C4(&e, &e);
    Vec f;
    f.x = -cam[2];
    f.y = -cam[3];
    f.z = -cam[4];
    fn_803134C4(&f, &f);
    Vec ax;
    fn_8031356C(&e, &f, &ax);
    f32 d = fn_8031354C(&e, &f);
    if (d >= 0.99f) {
        fn_80312318(m1);
    } else if (d <= -0.99f) {
        fn_80312830(m1, &ax, 3.1415927f);
    } else {
        fn_80312830(m1, &ax, fn_80295A90(d));
    }
    t = fn_800080B8(p->m3c);
    fn_80007EE4(p->m3c);
    t = t + n * 0x30;
    fn_80312344(t, m3);
    fn_8001E694(m3, m2);
    fn_8001E6D0(m3, m3);
    fn_80312378(m1, m2, m2);
    fn_8001E694(m2, m2);
    fn_80312378(m2, m3, t);
    fn_80312344(m0, p->m3c + 0x10);
}

/* No sky. The compiler inlines it into fn_800AF054, so the link drops the function itself; it stands here, because its
 * constant 1.5 comes before the 0.0 of fn_800AEEFC. */
#pragma push
#pragma force_active off
#pragma auto_inline on
static void Sky_Init(PicP* p) {
    p->m30 = 1;
    p->m38 = NULL;
    p->m3c = NULL;
    p->m40 = NULL;
    p->m34 = 1.5f;
}
#pragma pop

BOOL fn_800AEE68(void* p, const char* name) {
    char buf[0x40];
    if (name == NULL) {
        return 0;
    }
    NameRec* r = fn_800A7CE8(fn_800A7C28(name));
    if (r->name == NULL) {
        return 0;
    }
    fn_80290DDC(buf, "sky/%s/%s.cmp", r->name, r->name);
    if (fn_8023F9F4(buf) == 0x40000) {
        return 0;
    }
    fn_8023F1A0(buf, 0x2040);
    return 1;
}

static inline int FindNode(u8* m) {
    if (m != NULL) {
        int i = fn_80007630(m, "sun");
        if (i >= 0) {
            return i;
        }
    }
    return -1;
}

static inline void SetPos(Sub40* o, Vec v) {
    o->m34 = v;
}

void fn_800AEEFC(PicP* p) {
    f32 m3[12], m2[12], m1[12];
    if (p->m3c != NULL && p->m30 != 0) {
        Cam* c = fn_8000F470();
        fn_8031292C(m2, p->m34, p->m34, p->m34);
        fn_803128AC(m3, c->d4, 0.0f, c->dc);
        fn_80312378(m3, m2, m1);
        fn_80312344(m1, p->m3c + 0x10);
        fn_800081D4(p->m3c);
        fn_80007C58(p->m3c);
        fn_800180F0(p->m3c);
        fn_8001AFE0(p->m3c);
        fn_800AEC8C(p);
        int i = FindNode(p->m3c);
        if (i >= 0) {
            Vec v = fn_800076E8(p->m3c, i);
            if (p->m40 != NULL) {
                SetPos(p->m40, v);
                p->m40->m30 = 1;
            }
        }
    }
}

void fn_800AF054(PicP* p) {
    Sky_Init(p);
}

void fn_800AF078(PicP* p) {
    fn_800AEEFC(p);
}

void fn_800AF07C(PicP* p) {
    p->m30 = 0;
    if (p->m3c != NULL) {
        fn_80011CBC(fn_80006EE0, p->m3c);
        if (p->m38 != NULL) {
            fn_80011CBC(fn_8023F1A8, p->m38);
        }
        p->m3c = NULL;
        p->m38 = NULL;
        if (p->m40 != NULL) {
            fn_80081A90(p->m40);
            p->m40 = NULL;
        }
    }
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_803824E0[];
#else
#pragma push
#pragma pool_strings off /* the name of the process is an object of its own */
/* The script of the process. Command words: rJ_800799AC/NOTES.md, "Script format". */
void* lbl_803824E0[10] = {
    (void*)0x2003, (void*)"E_BSkyActor",
    (void*)0x641002,                   /* layer 100: the end of the battle ends all its processes (fn_800A99C4) */
    (void*)0x200F, (void*)fn_800AF054, /* no sky yet */
    (void*)0x2004, (void*)fn_800AF07C, /* when it ends: frees the sky */
    (void*)0x201A, (void*)fn_800AF078, /* every frame: draws it */
    0,
};
#pragma pop
#endif

void* fn_800AF104(void* parent) {
    return fn_80081050(lbl_803824E0, parent);
}

void* fn_800AF114() {
    return fn_80083B84(lbl_803824E0);
}

} // extern "C"
