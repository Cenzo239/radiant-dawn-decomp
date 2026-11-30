/* fn_8000AB6C..fn_8000B958: the animation track evaluators, exact (round m36). fn_8000AB6C (chunk type 6,
 * u8 result), fn_8000AE38 (8), fn_8000B100 (9), fn_8000B3C8 (10, scale 1/16), fn_8000B690 (11) and fn_8000B958 (12):
 * find the chunk of the given type, binary-search the key frames of track id, interpolate (kind 0 linear,
 * kind 1 step) and store the scaled value.
 * Lever: the evaluation (from `n = t->n` on, with the expanded key search) is a `static inline f32 evalTrack(t, frame)`
 * and the caller only does the chunk/track lookup (two small inlines) and the store. As inline locals the search
 * values are coloured in another order than as the function's own locals (the old equiv/ macro draft stayed at
 * 32 words through ~10,000 declaration orders); the inline's declaration order below came from a hill climb
 * (148 evaluations). */
#include "game/rA_800068A0/types.h"
typedef struct AChunk { u32 type; void* data; struct AChunk* next; } AChunk;
typedef struct AList { AChunk* head; } AList;
typedef struct ASet { u16 count; u16* offs; } ASet;
typedef struct ATrack { u16 n; u16 kind; u16 keys[1]; } ATrack;
static inline ASet* findSet(AList* an, u32 type) {
    AChunk* c;
    if (an != 0) {
        for (c = an->head; c != 0; c = c->next) {
            if (c->type == type) {
                return (ASet*)c->data;
            }
        }
    }
    return 0;
}
static inline ATrack* getTrack(ASet* set, int id) {
    if (set->offs[id] == 0xFFFF) return 0;
    return (ATrack*)((u8*)set + set->offs[id]);
}
static inline f32 evalTrack(ATrack* t, f32 frame) {
    s32 last;
    f32 v;
    s16 f0;
    s16 v1;
    s16 f1;
    int kv;
    int n;
    int kv2;
    int kind;
    s32 lo;
    s16 v0;
    s32 hi;
    s32 mid;
    int i;
    int has;
    u16* keys;

    n = t->n;
    keys = (u16*)((u8*)t + 4);
    kind = t->kind;
    f0 = -1;
    f1 = -1;
    v1 = 0;
    if (n == 0) {
        v = 0.0f;
        goto done;
    }
    if (n == 0) {
        i = -1;
        goto sdone;
    }
    last = n - 1;
    hi = last;
    lo = 0;
    while (lo <= hi) {
        mid = lo + ((hi - lo) >> 1);
        kv = keys[mid * 2];
        if (kv < (s32)frame) {
            lo = mid + 1;
        } else if (kv > (s32)frame) {
            hi = mid - 1;
        } else {
            i = mid;
            goto sdone;
        }
    }
    if (hi < 0) {
        i = -1;
        goto sdone;
    }
    if (lo > last) {
        i = last;
        goto sdone;
    }
    kv2 = keys[lo * 2];
    i = lo - 1;
    if (kv2 <= (s32)frame) {
        i = lo;
    }
sdone:
    if (i < 0) {
        v0 = keys[1];
        has = 0;
    } else if (i < n - 1) {
        f0 = keys[i * 2];
        v0 = keys[i * 2 + 1];
        f1 = keys[(i + 1) * 2];
        v1 = keys[(i + 1) * 2 + 1];
        goto yes;
    } else {
        has = 0;
        v0 = keys[i * 2 + 1];
        goto no;
yes:
        has = 1;
no:;
    }
    if (!has) {
        v = v0;
        goto done;
    }
    switch (kind) {
    case 0:
        v = (f32)v0 + (f32)(v1 - v0) * (frame - (f32)f0) / (f32)(f1 - f0);
        break;
    case 1:
        v = v0;
        break;
    default:
        v = 0.0f;
        break;
    }
done:
    return v;
}

#define ANIM_TRACK_FN(NAME, TYPE, OUT_T, STORE) \
    extern "C" int NAME(AList* an, int id, OUT_T* out, f32 frame) { \
        ASet* set; \
        ATrack* t; \
        set = findSet(an, TYPE); \
        if (set == 0) return 0; \
        t = getTrack(set, id); \
        if (t == 0) return 0; \
        STORE; \
        return 1; \
    }

ANIM_TRACK_FN(fn_8000AB6C, 6, u8, *out = evalTrack(t, frame))
ANIM_TRACK_FN(fn_8000AE38, 8, f32, *out = 0.0009765625f * evalTrack(t, frame))
ANIM_TRACK_FN(fn_8000B100, 9, f32, *out = 0.0009765625f * evalTrack(t, frame))
ANIM_TRACK_FN(fn_8000B3C8, 10, f32, *out = 0.0625f * evalTrack(t, frame))
ANIM_TRACK_FN(fn_8000B690, 11, f32, *out = 0.0009765625f * evalTrack(t, frame))
ANIM_TRACK_FN(fn_8000B958, 12, f32, *out = 0.0009765625f * evalTrack(t, frame))
