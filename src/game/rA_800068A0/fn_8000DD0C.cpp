/* fn_8000DD0C: evaluates one node's transform at time t: resets the transform, copies the parts the node defines,
 * then samples the node's animation track over it (proposed name: evalNodeTransform). `sample` is fn_8000D228 inlined.
 * GQR setup, the f32->s16 cast and the s16->f32 load use OSFastCast-style inlines (quantized loads and stores
 * have no plain C form).
 * Register levers: the four s16 key loads go through accessors of different inline depth (values deepest, then the
 * first frame, then the second): deeper loads get their registers chosen later, loads of equal depth in load order;
 * the Hermite sum is a nested inline that gets the ratio and both tangents as unnamed argument expressions and
 * returns value0 + r; `la`/`lb` are named copies of the last index; the locals of evalC and sample are declared in
 * reverse colouring order.
 * With `-ipa file` the accessors are not needed: the four LD5 calls written directly in `sample` match, with the
 * locals of evalC declared in the opposite order. */
#include "game/rA_800068A0/types.h"
extern "C" {
typedef struct TrA { u16 id; u8 shift; u8 x3; u16 x4; u16 n; int ofs; } TrA;
typedef struct TrC { int id; int n; int ofs; int ofs2; f32 def; } TrC;
typedef struct KA { s16 f; s16 v; } KA;
typedef struct KC { int f; f32 v; f32 in; f32 out; } KC;
typedef struct NTrack NTrack;
typedef struct NAnm { u8 x0[0xC]; u32 flags; u8 x10[0x1C - 0x10]; int ntr; NTrack* trs; void* tracks; s16* idx; void* keys; } NAnm;
struct NTrack { u32 node; u32 flags; int first; int cnt; };
static inline void SetG5(register u32 v) { asm { mtspr 0x395, v } }
static inline f32 LD5(register const void* p) { register f32 r; asm { psq_l r, 0(p), 1, 5 } return r; }
static inline int dec(u32 v) { return (v & 0x7FFFF) - (v & 0x80000); }
static inline f32 herm(f32 value0, f32 value1, f32 m0, f32 m1, f32 s) {
    f32 s2, s3, h01, h10, h11, r;
    s2 = s * s;
    s3 = s * s2;
    h01 = -2.0f * s3 + 3.0f * s2;
    h10 = s + (s3 - 2.0f * s2);
    h11 = s3 - s2;
    r = h01 * (value1 - value0) + h10 * m0;
    r = h11 * m1 + r;
    return value0 + r;
}
static inline f32 evalC(TrC* e, NAnm* o, f32 t) {
    f32 value;
    int ix;
    f32 dt;
    f32 frame1;
    KC* kc;
    f32 value1;
    f32 frame0;
    if (e->n == 0) return e->def;
    kc = (KC*)o->keys + e->ofs2;
    ix = o->idx[e->ofs + (int)t];
    if (ix < 0) {
        frame0 = 0.0f;
        value = e->def;
    } else {
        kc += ix;
        frame0 = kc->f;
        value = kc->v;
        kc++;
    }
    if (ix == e->n - 1) return value;
    value1 = kc->v;
    frame1 = kc->f;
    switch (e->id) {
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
        if (kc->out < 300000.0f) {
            dt = frame1 - frame0;
            return herm(value, value1, dt * kc->in, dt * kc->out, (t - frame0) / dt);
        }
        return value;
    default:
        return (value1 - value) * ((t - frame0) / (frame1 - frame0)) + value;
    }
}
static inline f32 S16ToF32(const s16* p) { return LD5(p); }
static inline f32 ReadS16(const s16* p) { return S16ToF32(p); }
static inline f32 KeyValue(const KA* k) { return ReadS16(&k->v); }
static inline f32 lerpS16(const KA* p, f32 t) {
    f32 value0;
    f32 value1;
    f32 frame0;
    f32 frame1;
    value0 = KeyValue(&p[0]);
    value1 = KeyValue(&p[1]);
    SetG5(0x00070007);
    frame0 = ReadS16(&p[0].f);
    frame1 = LD5(&p[1].f);
    return value0 + (value1 - value0) * (t - frame0) / (frame1 - frame0);
}
static inline void sample(f32 t, NAnm* o, NTrack* tr, u32 k, f32* out) {
    f32 vb0;
    int kv2;
    f32 fb1;
    f32 fb0;
    f32 vb1;
    int i3;
    u32 q;
    int m;
    u16 n;
    KA* keys;
    TrA* a;
    u32 a0;
    int i;
    int s;
    int la;
    int mid;
    int hi;
    int lo;
    int m2;
    u16 n2;
    u32* keys2;
    int last;
    int s2;
    int lb;
    TrA* b;
    int mid2;
    int i2;
    u32 a1;
    int lo2;
    TrC* e;
    int kv;
    if (o->flags & 0x10) {
        i = 0;
        a = (TrA*)o->tracks + tr->first;
        for (; i < tr->cnt; i++, a++) {
            f32 v;
            keys = (KA*)o->keys + a->ofs;
            q = a->shift << 8 | 7;
            SetG5(q | q << 16);
            n = a->n;
            if ((int)k >= keys[n - 1].f) {
                v = LD5(&(keys + (u16)n)[-1].v);
            } else if ((int)k < keys[0].f) {
                v = LD5(&keys[0].v);
            } else {
                KA* p;
                if (n == 0) { s = -1; goto da; }
                m = n;
                hi = m - 1;
                lo = 0;
                while (lo <= hi) {
                    mid = lo + ((hi - lo) >> 1);
                    kv = *(u16*)&keys[mid].f;
                    if (kv < (int)k) {
                        lo = mid + 1;
                    } else if (kv > (int)k) {
                        hi = mid - 1;
                    } else {
                        s = mid;
                        goto da;
                    }
                }
                if (hi < 0) { s = -1; goto da; }
                la = m - 1;
                if (lo > la) { s = la; goto da; }
                s = lo - 1;
                if (keys[lo].f <= (int)k) s = lo;
da:
                p = &keys[s];
                v = lerpS16(p, t);
            }
            out[a->id] = v;
        }
    } else if (o->flags & 0x20) {
        i2 = 0;
        b = (TrA*)o->tracks + tr->first;
        for (; i2 < tr->cnt; i2++, b++) {
            f32 vb;
            keys2 = (u32*)o->keys + b->ofs;
            n2 = b->n;
            m2 = n2;
            last = m2 - 1;
            if (k >= keys2[last] >> 20) {
                vb = dec((keys2 + (u16)n2)[-1]);
            } else if (k < keys2[0] >> 20) {
                vb = dec(keys2[0]);
            } else {
                if (n2 == 0) { s2 = -1; goto db; }
                lo2 = 0;
                while (lo2 <= last) {
                    mid2 = lo2 + ((last - lo2) >> 1);
                    kv2 = keys2[mid2] >> 20;
                    if (kv2 < (int)k) {
                        lo2 = mid2 + 1;
                    } else if (kv2 > (int)k) {
                        last = mid2 - 1;
                    } else {
                        s2 = mid2;
                        goto db;
                    }
                }
                if (last < 0) { s2 = -1; goto db; }
                lb = m2 - 1;
                if (lo2 > lb) { s2 = lb; goto db; }
                s2 = lo2 - 1;
                if ((keys2[lo2] >> 20) <= k) s2 = lo2;
db:
                a0 = keys2[s2];
                a1 = keys2[s2 + 1];
                vb0 = dec(a0);
                vb1 = dec(a1);
                fb0 = a0 >> 20;
                fb1 = a1 >> 20;
                vb = vb0 + (vb1 - vb0) * (t - fb0) / (fb1 - fb0);
            }
            vb /= (f32)(1 << b->shift);
            out[b->id] = vb;
        }
    } else {
        i3 = 0;
        e = (TrC*)o->tracks + tr->first;
        for (; i3 < tr->cnt; i3++, e++) {
            out[e->id] = evalC(e, o, t);
        }
    }
}
#pragma inline_max_size(20000)

typedef struct NXf { f32 scale[3]; f32 rot[3]; f32 trans[3]; f32 rotOfs[3]; f32 rotPivot[3]; f32 sclPivot[3]; f32 rotPivot2[3]; f32 sclPivot2[3]; f32 rotPost[3]; f32 quat[4]; u8 x7C[0x30]; } NXf;
typedef struct NNode { u8 x0[0xC]; u32 flags; u8 x10[0x40 - 0x10]; NXf x; u32 id : 12; u32 rest : 20; } NNode;
extern NAnm* fn_80007F10(void* a);
extern f32 fn_800081B4(void* a);
extern void fn_8017F44C(void* d, int v, u32 n);
extern void fn_8017F480(void* d, const void* s, u32 n);
extern void fn_8017F4A0(void* d, const void* s, u32 n);
static inline void FastCast(void) {
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr 0x392, r3
        li r3, 5
        oris r3, r3, 5
        mtspr 0x393, r3
        li r3, 6
        oris r3, r3, 6
        mtspr 0x394, r3
        li r3, 7
        oris r3, r3, 7
        mtspr 0x395, r3
    }
}
static inline s16 f2s(register f32 v) { u32 tmp; register u32* p = &tmp; register s16 out; asm { psq_st v, 0(p), 1, 5; lha out, 0(p) } return out; }
NTrack* fn_8000DD0C(f32 t, void* a, NNode* n, NXf* x) {
    NAnm* o;
    int k;
    NTrack* tr;
    u32 f;
    int c;
    o = fn_80007F10(a);
    if (o == 0) return 0;
    if (t < 0.0f) t = fn_800081B4(a);
    fn_8017F44C(x, 0, sizeof(NXf));
    x->scale[0] = 1.0f;
    x->scale[1] = 1.0f;
    x->scale[2] = 1.0f;
    FastCast();
    k = f2s(t);
    f = n->flags;
    if (f & 8) {
        fn_8017F480(x->scale, n->x.scale, 12);
        if (f & 0x100) {
            fn_8017F480(x->sclPivot, n->x.sclPivot, 12);
            if (f & 0x400) fn_8017F480(x->sclPivot2, n->x.sclPivot2, 12);
        }
    }
    if (f & 0x20) fn_8017F480(x->trans, n->x.trans, 12);
    if (f & 0x10) {
        fn_8017F480(x->rot, n->x.rot, 12);
        if (f & 0x40) fn_8017F480(x->rotOfs, n->x.rotOfs, 12);
        if (f & 0x800) fn_8017F480(x->rotPost, n->x.rotPost, 12);
        if (f & 0x80) {
            fn_8017F480(x->rotPivot, n->x.rotPivot, 12);
            if (f & 0x200) fn_8017F480(x->rotPivot2, n->x.rotPivot2, 12);
        }
    }
    c = o->ntr;
    tr = o->trs;
    for (; c > 0; c--, tr++) {
        if (tr->node == n->id) {
            u32 g = tr->flags | n->flags;
            if (g & 8) {
                fn_8017F480(x->scale, n->x.scale, 12);
                if (g & 0x100) {
                    fn_8017F480(x->sclPivot, n->x.sclPivot, 12);
                    if (g & 0x400) fn_8017F480(x->sclPivot2, n->x.sclPivot2, 12);
                }
            }
            if (g & 0x20) fn_8017F480(x->trans, n->x.trans, 12);
            if (g & 0x10) {
                fn_8017F480(x->rot, n->x.rot, 12);
                if (g & 0x40) fn_8017F480(x->rotOfs, n->x.rotOfs, 12);
                if (g & 0x800) fn_8017F480(x->rotPost, n->x.rotPost, 12);
                if (g & 0x80) {
                    fn_8017F480(x->rotPivot, n->x.rotPivot, 12);
                    if (g & 0x200) fn_8017F480(x->rotPivot2, n->x.rotPivot2, 12);
                }
                if (o != 0 && (o->flags & 2)) fn_8017F4A0(x->quat, n->x.quat, 16);
            }
            sample(t, o, tr, k, (f32*)x);
            return tr;
        }
    }
    return 0;
}
}
