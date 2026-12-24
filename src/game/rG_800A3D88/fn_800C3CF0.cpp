/* The face table (face/facedata.bin), the face slots (lbl_803E50D0), the small pictures (64x64, from a face's own file or
   from face/minipack.cms) and the creation of the face process. These functions are together because they share the
   string pool of the unit (0x80365E0C). Types and variables: face.h.
   In fn_800C5EA4: `par` as a cast copy of a u32 parameter, and the slot offset as an own local assigned right
   after the face lookup with a self-copy (`k = i * (int)sizeof(Face*); k = (int)(unsigned)k;`): it is coloured after r
   and par and stays after the call. */
#include "game/rG_800A3D88/face.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the string pool of the unit is .rodata (0x80365E0C) */

extern "C" {

void fn_80076D48(const char*, FaceRec*);
int fn_801D09F0();
void fn_8023F1A0(const char*, int);
int* fn_80075FB4(const char*, int);
void fn_800763E0(const char*);
char* strcpy(char*, const char*);
void fn_80291110(char*, const char*);
#if TARGET_PC
FE10_PROTO int fn_8023F880(const char*);
#else
void fn_8023F880(const char*);
#endif
FaceRec* fn_80076F54(const char*);
#if TARGET_PC
FE10_PROTO char * fn_80291480(const char*, const char*);
#else
int fn_80291480(const char*, const char*);
#endif

// file of the face table, for the wide screen or the normal one
static inline const char* TableFile(BOOL wide) {
    return wide ? "face/wide/facedata.bin" : "face/facedata.bin";
}

void fn_800C3CF0() {
    fn_8023F1A0(TableFile(fn_801D09F0()), 0xC20);
}

void fn_800C3D30(FaceTable* t) {
    int* h = fn_80075FB4(TableFile(fn_801D09F0()), 0x20);
    t->n = h[0];
    t->base = h[1];
    FaceRec* e;
    int off;
    int i;
    i = 0;
    off = 0;
    for (; i < t->n; off += sizeof(FaceRec), i++) {
        e = (FaceRec*)(t->base + off);
        fn_80076D48(*(const char**)(t->base + off), e);
        if (e->flags & 4) {
            fn_80076D48(e->name2, e);
        }
    }
}

void fn_800C3DF0(FaceTable* t) {
    fn_800763E0(TableFile(fn_801D09F0() == 0)); // the table of the other screen
    int* h = fn_80075FB4(TableFile(fn_801D09F0()), 0x20);
    t->n = h[0];
    t->base = h[1];
}

static inline const char* FaceDir() {
    return fn_801D09F0() ? "face/wide/" : "face/";
}

static inline void MakePath2(FaceRec* r, char* out) {
    char tmp[0x40];
    strcpy(tmp, FaceDir());
    fn_80291110(tmp, r->file);
    strcpy(out, tmp);
}

void fn_800C3E70(FaceRec* r, char* out) {
    MakePath2(r, out);
}

void fn_800C3EE0(FaceRec* r, u32 flags) {
    char out[0x40];
    MakePath2(r, out);
    fn_8023F1A0(out, (u16)(flags & ~0x40) | 0x80);
}

#if TARGET_PC
int fn_800C3F64(FaceRec* r) {
    char out[0x40];
    MakePath2(r, out);
    return fn_8023F880(out);
}
#else
void fn_800C3F64(FaceRec* r) {
    char out[0x40];
    MakePath2(r, out);
    fn_8023F880(out);
}
#endif

// record of a face, or the one of the dummy face
static inline FaceRec* FindFace(const char* name) {
    FaceRec* r = fn_80076F54(name);
    if (r != NULL) {
        return r;
    }
    return fn_80076F54("FID_DUMMY");
}

FaceRec* fn_800C3FD0(const char* name) {
    return FindFace(name);
}

Face* fn_800C400C(int i) {
    return lbl_803E50D0[i];
}

BOOL fn_800C4020(const char* s) {
    return fn_80291480(s, "FID_L_") != 0;
}

const char* fn_800D0864(const char*);

const char* fn_800C4058(const char* name) {
    return fn_800D0864(FindFace(name)->msg);
}

Face* fn_800C409C(s8 v) {
    int k = v;
    if (k < 0) {
        return NULL;
    }
    Face** t;
    Face* s;
    int i;
    t = lbl_803E50D0;
    i = 0;
    for (; i < 8; t++, i++) {
        s = *t;
        if (s != NULL && k == s->m43) {
            return lbl_803E50D0[i];
        }
    }
    return NULL;
}

void fn_800C4210() {
    lbl_803E50D0[0] = NULL;
    lbl_803E50D0[1] = NULL;
    lbl_803E50D0[2] = NULL;
    lbl_803E50D0[3] = NULL;
    lbl_803E50D0[4] = NULL;
    lbl_803E50D0[5] = NULL;
    lbl_803E50D0[6] = NULL;
    lbl_803E50D0[7] = NULL;
}

void fn_80081A90(void*);

void fn_800C4240(Face* s) {
    if (s != NULL) {
        Face** p = &lbl_803E50D0[s->m40];
        if (*p != NULL) {
            fn_80081A90(*p);
        }
        *p = NULL;
    }
}

void fn_800C429C(Face* s) {
    if (s != NULL) {
        Face** p = &lbl_803E50D0[s->m40];
        if (*p != NULL) {
            fn_80081A90(*p);
        }
        *p = NULL;
    }
}

void fn_800C42F8(int i) {
    if (lbl_803E50D0[i] != NULL) {
        fn_80081A90(lbl_803E50D0[i]);
    }
    lbl_803E50D0[i] = NULL;
}

void fn_800C4348() {
    Face* z = NULL;
    Face** t = lbl_803E50D0;
    for (int i = 0; i < 8; i++, t++) {
        if (*t != NULL) {
            fn_80081A90(*t);
        }
        *t = z;
    }
}

void fn_803080DC(u32, u32, u32, u32);

void fn_800C43B0(void* a, u32 v) {
    fn_803080DC(v >> 16, 0, v & 0xFFFF, 0x1E0);
}

// Small pictures: drawn at once (prio 0) or put into the ring lbl_803E5130 for fn_800C43C4.
void fn_8007E154();
void fn_8007E164();
#if TARGET_PC
FE10_PROTO void fn_8007E41C(void*, p32arg, int, int);
#else
void fn_8007E41C(void*, int, int, int);
#endif
void fn_8007E7DC(int);
void* fn_800C79A0(const char*);
void fn_800C7A98(const char*);
void fn_800800D4(int);
void fn_80080430(f32, f32, f32, f32, f32, f32);
void fn_80080388(f32, f32, f32, f32);
void fn_800803C8(f32, f32, f32, f32);
void fn_80080578(int);
void fn_80080494();
void fn_80080308();
#if TARGET_PC
FE10_PROTO void* fn_8007E4C4(p32arg);
#else
void* fn_8007E4C4(int);
#endif
void fn_80312344(void*, void*);
#if TARGET_PC
FE10_PROTO void fn_80080910(ptr32<const void>, ptr32<const void>);
#else
void fn_80080910(void (*)(FaceQuad*), FaceQuad*);
#endif
void fn_800C43C4(FaceQuad*);

void fn_800C48A8(int x, int y, int col, Face* f, int prio) {
    fn_8007E154();
    int idx;
    FaceRec* d = f->m34;
    idx = d->m22;
    if (idx == 0xFFFF) idx = 0;
    fn_8007E41C(fn_800C79A0(d->name), idx, 0, 0x11);
    fn_800C7A98(d->name);
    fn_8007E7DC((u8)col);
    fn_8007E164();
    if (prio == 0) {
        fn_800800D4(1);
        fn_80080430(x, y, 0.0f, 0.0f, 64.0f, 64.0f);
        fn_80080578(0);
        if ((f->flags & 1) == 1) fn_80080494();
        fn_80080308();
    } else {
        FaceQuad* r = &lbl_803E5130[lbl_804CB6C8];
        r->x = x; r->y = y; r->w = 0x40; r->h = 0x40; r->color = col;
        fn_80312344(fn_8007E4C4(0), r->mtx);
        r->res = f->m30;
        r->idx = f->m34->m22;
        r->prio = prio;
        if ((f->flags & 1) == 1) r->flip = 1; else r->flip = 0;
        lbl_804CB6C8++;
        if (lbl_804CB6C8 >= 100) lbl_804CB6C8 = 0;
        fn_800800D4(0xB);
        fn_80080910(fn_800C43C4, r);
        fn_80080308();
    }
}

void fn_800068EC(void*, const char*, int);
void fn_80006A2C(void*);

void fn_800C4A58(void* p) {
    fn_800068EC(p, fn_801D09F0() ? "face/wide/minipack.cms" : "face/minipack.cms", 0x80);
}

void fn_800C4AA8(void* p) {
    fn_80006A2C(p);
}

void fn_800C4AAC(void* tex, const char* name, int x, int y, int col, int prio) {
    FaceRec* fr = FindFace(name);
    if (fr == NULL || fr->m2c < 0) return;
    fn_8007E154();
    fn_8007E41C(tex, fr->m2c, 0, 0x11);
    fn_8007E7DC((u8)col);
    fn_8007E164();
    if (prio == 0) {
        fn_800800D4(1);
        fn_80080430(x, y, 0.0f, 0.0f, 64.0f, 64.0f);
        fn_80080578(0);
        fn_80080308();
    } else {
        FaceQuad* r = &lbl_803E5130[lbl_804CB6C8];
        r->x = x; r->y = y; r->w = 0x40; r->h = 0x40; r->color = col;
        fn_80312344(fn_8007E4C4(0), r->mtx);
        r->res = tex;
        r->idx = fr->m2c;
        r->prio = prio;
        lbl_804CB6C8++;
        if (lbl_804CB6C8 >= 100) lbl_804CB6C8 = 0;
        fn_800800D4(0xB);
        fn_80080910(fn_800C43C4, r);
        fn_80080308();
    }
}

void fn_800C4C3C(void* tex, const char* name, int x, int y, int w, int h, int col, int prio) {
    FaceRec* fr = FindFace(name);
    fn_8007E154();
    fn_8007E41C(tex, fr->m2c, 0, 0x11);
    fn_8007E7DC((u8)col);
    fn_8007E164();
    if (prio == 0) {
        fn_800800D4(1);
        fn_80080388(x, y, w, h);
        fn_800803C8(0.0f, 0.0f, 64.0f, 64.0f);
        fn_80080578(0);
        fn_80080308();
    } else {
        FaceQuad* r = &lbl_803E5130[lbl_804CB6C8];
        r->x = x; r->y = y; r->w = w; r->h = h; r->color = col;
        fn_80312344(fn_8007E4C4(0), r->mtx);
        r->res = tex;
        r->idx = fr->m2c;
        r->prio = prio;
        lbl_804CB6C8++;
        if (lbl_804CB6C8 >= 100) lbl_804CB6C8 = 0;
        fn_800800D4(0xB);
        fn_80080910(fn_800C43C4, r);
        fn_80080308();
    }
}

// Creation of a face in slot i, and in the first free slot.
#if TARGET_PC
FE10_PROTO Face* fn_80081050(void*, p32arg);
#else
Face* fn_80081050(void*, int);
#endif

#pragma use_lmw_stmw on
Face* fn_800C5EA4(int i, const char* name, int x, int y, u32 fl, int z, u32 par0) {
    Face* f;
    FaceRec* r;
    int par = (int)par0;
    int k;
    r = FindFace(name); k = i * (int)sizeof(Face*); k = (int)(unsigned)k;
    if (*(Face**)((u8*)lbl_803E50D0 + k) != NULL) return NULL;
    if (fl & 0x100) {
        if (par == 0) par = 3;
        f = fn_80081050(lbl_803827A8, par);
        f->m34 = r;
        f->m40 = i;
        f->x = x;
        f->y = y;
        f->flags = fl;
        f->m41 = -1;
        f->m42 = 0;
        if (fl & 0x400) {
            f->flags &= ~0xC00;
            if (f->m34->m24 == 0) f->flags |= 0x800;
        }
        f->m4c = NULL;
        f->m50 = NULL;
        *(Face**)((u8*)lbl_803E50D0 + k) = f;
        f->m30 = NULL;
        return f;
    } else {
        if (par == 0) par = 3;
        f = fn_80081050(lbl_803827C0, par);
        f->m34 = r;
        f->m40 = i;
        f->x = x;
        f->y = y;
        f->flags = fl;
        f->m41 = -1;
        f->m42 = 0;
        if (fl & 0x400) {
            f->flags &= ~0xC00;
            if (f->m34->m24 == 0) f->flags |= 0x800;
        }
        f->m4c = NULL;
        f->m50 = NULL;
        *(Face**)((u8*)lbl_803E50D0 + k) = f;
        if (fn_80291480(name, "FID_L_")) f->flags |= 0x1000;
        if (!(fl & 0x200)) {
            if (r->flags & 2) f->m4c = (FaceAnim*)fn_80081050(lbl_803827F8, (int)f);
            if (r->flags & 1) f->m50 = (FaceAnim*)fn_80081050(lbl_80382814, (int)f);
        }
        f->m30 = NULL;
    }
    return f;
}

Face* fn_800C6210(const char* name, u32 fl) {
    char* base;
    int off;
    int s;
    int i;
    FaceRec* r;
    Face* f;

    for (i = 0; i < 8; i++) {
        if (lbl_803E50D0[i] == NULL) { s = i; break; }
    }
    if (i == 8) return NULL;
    base = (char*)lbl_803E50D0;
    off = s * 4;
    if (*(Face**)(base + off) != NULL) return NULL;
    f = fn_80081050(lbl_803827A8, 3);
    r = FindFace(name);
    f->m34 = r;
    f->m40 = s;
    f->m41 = -1;
    f->m42 = 0;
    f->flags = (fl | 0x400) & ~0xC00;
    if (r->m24 == 0) f->flags |= 0x800;
    f->m43 = -1;
    if (fn_80291480(name, "FID_L_")) f->flags |= 0x1000;
    *(Face**)(base + off) = f;
    f->m30 = fn_800C79A0(f->m34->name);
    return f;
}
#pragma use_lmw_stmw off

} // extern "C"
