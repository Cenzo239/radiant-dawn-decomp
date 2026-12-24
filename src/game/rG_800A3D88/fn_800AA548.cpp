#include "game/rG_800A3D88/types.h"

#pragma pool_strings on
#pragma readonly_strings on

// Battle map actor (one original file, 0x800AA444-0x800AAD38): the map behind the characters.
extern "C" {

extern u8 lbl_804CB834;

struct Vec {
    f32 x, y, z;
};

struct Sub18 {
    u8 pad[0x30];
    u8 m30;
};

/* The map's model (MapModel in rL_80133EB4). */
struct Mdl {
    u8 pad[0x18];
    Sub18* m18;
    u8 pad1c[0x78 - 0x1C];
    f32 m78;
    u8 pad7c[0xCC - 0x7C];
    u8 cc;
    u8 padcd[3];
    f32 d0;
    Vec d4;
    f32 e0;
    u8 e4[1];
};

/* Entry of FE10BMapModel (lbl_804CB664). */
struct Res54 {
    void* m0;
    u8 pad4[4];
    u8 m8;
    u8 m9;
    u8 ma, mb;
    u8 mc, md;
    s16 me, m10, m12; /* position */
    s16 m14;          /* angle */
    s16 m16;          /* scale, 8 fraction bits */
};

struct Ev {
    u8 pad[0x30];
    u8 m30, m31, m32, m33, m34;
    u8 pad35[3];
    Vec m38;
    f32 m44, m48;
    u8 m4c, m4d, m4e;
    u8 pad4f;
    Mdl* m50;
    Res54* m54;
    void* m58;
};

void fn_80312344(void*, void*);
void fn_8001E6D0(void*, void*);
void fn_80312494(void*, void*);
void fn_80312DB4(f32*, Vec*, Vec*);
void fn_8013AF10(void*);
void fn_801364AC(void*);
void fn_8013B8D0(void*);
int fn_8013B74C(void*, int);
void fn_8013B2B8(void*);
void fn_80146FBC(void*, f32);
void fn_80135554(void*);
void fn_8013B974();
Mdl* fn_8013B920(u8);
int fn_80139A7C(Mdl*, void*, int);
#if TARGET_PC
FE10_PROTO int fn_80139964(void*, int, p32arg);
#else
int fn_80139964(void*, int, int);
#endif
void fn_80011CBC(void (*)(), void*);
void fn_80021754(int*);
void* fn_800A7948(int);
void* fn_800A7B38(const char*);
Res54* fn_800A66C4(void*, int);
void fn_800A6588(Res54*);
void fn_800A6618(Res54*);
void fn_800A66B0(Res54*);
f32 fn_800A84A4(const char*);

static inline void Ev_Sync(Ev* e) {
    if (e->m50 == NULL) {
        return;
    }
    if (e->m4c) {
        e->m50->cc = 1;
    } else {
        e->m50->cc = 0;
    }
    e->m50->e0 = e->m44;
    Vec t = e->m38;
    e->m50->d4 = t;
    e->m50->d0 = e->m48;
    fn_8013AF10(e->m50);
    fn_801364AC(e->m50);
}

void fn_800AA444(Ev* e) {
    e->m30 = 1;
    Vec v;
    *(u32*)&v.x = 0;
    *(u32*)&v.y = 0;
    *(u32*)&v.z = 0;
    e->m50 = NULL;
    e->m58 = NULL;
    e->m54 = NULL;
    e->m33 = 0x32;
    e->m34 = 0x32;
    e->m32 = 0;
    e->m38 = v;
    e->m4d = 0;
    e->m4e = 0;
    e->m4c = 0;
    e->m44 = 0.0f;
    e->m48 = 3.0f;
    e->m31 = 1;
    e->m50 = NULL;
}

BOOL fn_800AA4C0(Ev* e, const char* name, int i) {
    void* a = fn_800A7B38(name);
    if (a == NULL) {
        return 0;
    }
    Res54* r = fn_800A66C4(a, i);
    if (fn_80139964(r->m0, e->m31, e->m4e != 0 ? 0x20 : 0x2240) == 0) {
        return 0;
    }
    return 1;
}

int fn_800AA548(Ev* e, const char* name, int k) {
    if (e->m50 != NULL) {
        fn_80011CBC(fn_8013B974, NULL);
        e->m50 = NULL;
    }
    Res54* o = e->m54;
    if (o != NULL) {
        if (e->m4d != 0) fn_800A66B0(o);
        e->m54 = NULL;
    }
    e->m58 = NULL;
    e->m58 = fn_800A7B38(name);
    e->m32 = k;
    if (e->m58 == NULL) return 0;
    e->m54 = fn_800A66C4(e->m58, k);
    if (e->m54 == NULL) return 0;
    if (e->m4d != 0) fn_800A6618(e->m54);
    Mdl* m = fn_8013B920(e->m31);
    e->m50 = m;
    if (fn_80139A7C(m, e->m54->m0, e->m4e != 0 ? 0x20 : 0x2240) == 0) return 0;
    e->m33 = e->m54->ma;
    if (e->m33 == 0) e->m33 = fn_800A84A4("\x88\xDA\x93\xAE\x8C\xC0\x8A\x45"); /* "movement limit" */
    e->m34 = e->m54->mb;
    if (e->m34 == 0) e->m34 = fn_800A84A4("\x83\x4A\x83\x81\x83\x89\x8C\xC0\x8A\x45"); /* "camera limit" */
    if (e->m54->m8 & 2) {
        int z = 0;
        fn_80021754(&z);
    }
    fn_800A6588(e->m54);
    Res54* r = e->m54;
    if (r != NULL) {
        if (r->m8 & 8) e->m4c = 1;
        else e->m4c = 0;
        e->m44 = r->m14;
        e->m38.x = r->me;
        e->m38.y = r->m10;
        e->m38.z = r->m12;
        e->m48 = 0.00390625f * (f32)r->m16;
        if (0.0f == e->m48) e->m48 = 3.0f;
    }
    Ev_Sync(e);
    return 1;
}

struct Arg4 {
    u8 pad[0x44];
    Vec v;
};

void fn_800AA848(Ev* e, Arg4* a) {
    f32 m[12];
    if (e->m50 != NULL && a != NULL) {
        fn_80312344(e->m50->e4, m);
        fn_8001E6D0(m, m);
        fn_80312494(m, m);
        Vec v = a->v;
        fn_80312DB4(m, &v, &v);
        e->m38 = v;
        Ev_Sync(e);
    }
}

static inline void Ev_SyncF(Ev* e, u8 f) {
    if (e->m50 == NULL) {
        return;
    }
    if (f) {
        e->m50->cc = 1;
    } else {
        e->m50->cc = 0;
    }
    e->m50->e0 = e->m44;
    Vec t = e->m38;
    e->m50->d4 = t;
    e->m50->d0 = e->m48;
    fn_8013AF10(e->m50);
    fn_801364AC(e->m50);
}

void fn_800AA97C(Ev* e) {
    int f = !e->m4c;
    e->m4c = f;
    Ev_SyncF(e, f);
}

void fn_800AAA38(Ev* e) {
    e->m44 += 180.0f;
    Ev_Sync(e);
}

f32 fn_800AAAF8(Ev* e) {
    if (e->m50 == NULL) {
        return 0.0f;
    }
    return e->m50->m78;
}

void fn_800AAB14(Ev* e, u8 v) {
    e->m31 = v;
}

void fn_800AAB1C(Ev* e, u8 v) {
    if (e->m50 != NULL) {
        lbl_804CB834 = v;
        fn_8013B8D0(e->m50);
    }
}

void fn_800AAB38(Ev* e, int pct) {
    if (e->m50 != NULL && fn_8013B74C(e->m50, pct) != 0) {
        fn_8013B2B8(e->m50);
        fn_8013B8D0(e->m50);
    }
}

void fn_800AAB8C(Ev* e, u8 v) {
    e->m4e = v;
}

void fn_800AAB94(Ev* e, f32 v) {
    Mdl* m = e->m50;
    if (m != NULL) {
        Sub18* s = m->m18;
        if (s != NULL) {
            fn_80146FBC(s, v);
        }
    }
}

void* fn_800AABB4(Ev* e) {
    Res54* r = e->m54;
    if (r != NULL) {
        return fn_800A7948(r->mc);
    }
    return NULL;
}

u8 fn_800AABD0(Ev* e) {
    Res54* r = e->m54;
    if (r != NULL) {
        return r->md;
    }
    return 0;
}

void fn_800AABEC(Ev* e) {
    Mdl* m = e->m50;
    e->m30 = 1;
    if (m != NULL) {
        Sub18* s = m->m18;
        if (s != NULL) {
            s->m30 = 1;
        }
    }
}

void fn_800AAC14(Ev* e) {
    Mdl* m = e->m50;
    e->m30 = 0;
    if (m != NULL) {
        Sub18* s = m->m18;
        if (s != NULL) {
            s->m30 = 0;
        }
    }
}

BOOL fn_800AAC3C(Ev* e) {
    Res54* r = e->m54;
    if (r != NULL && (r->m8 & 4)) {
        return 1;
    }
    return 0;
}

void fn_800AAC64(Ev* e) {
    fn_800AA444(e);
}

void fn_800AAC68(Ev* e) {
    Mdl* m = e->m50;
    if (m != NULL && e->m54 != NULL && e->m30 != 0) {
        fn_80135554(m);
    }
}

void fn_800AAC98(Ev* e) {
    e->m30 = 0;
    if (e->m50 != NULL) {
        fn_80011CBC(fn_8013B974, NULL);
        e->m50 = NULL;
    }
    if (e->m54 != NULL) {
        if (e->m4d != 0) {
            fn_800A66B0(e->m54);
        }
        e->m54 = NULL;
    }
    e->m58 = NULL;
}

void* fn_80081050(void*, void*);
void* fn_80083B84(void*);
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_803821F8[];
#else
#pragma push
#pragma pool_strings off /* the name of the process is an object of its own */
/* Script of the process that the actor (Ev) is. Command words: rJ_800799AC/NOTES.md, "Script format". */
void* lbl_803821F8[10] = {
    (void*)0x2003, (void*)"E_BMapActor",
    (void*)0x641002,                   /* layer 100: the end of the battle ends all its processes (fn_800A99C4) */
    (void*)0x200F, (void*)fn_800AAC64, /* no map yet */
    (void*)0x2004, (void*)fn_800AAC98, /* when it ends: frees the map */
    (void*)0x201A, (void*)fn_800AAC68, /* every frame: updates it */
    0,
};
#pragma pop
#endif

void* fn_800AAD1C(void* parent) {
    return fn_80081050(lbl_803821F8, parent);
}

void* fn_800AAD2C() {
    return fn_80083B84(lbl_803821F8);
}

} // extern "C"
