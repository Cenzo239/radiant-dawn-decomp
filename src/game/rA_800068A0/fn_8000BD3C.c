#include "game/rA_800068A0/types.h"

#include "game/rA_800068A0/ganim.h"

/* GAnim_Get */
GAnim* fn_8000BD3C(void* res) {
    GAnim* an;
    if (res == NULL) {
        an = NULL;
    } else {
        an = fn_8023F1A4(res, 0);
        if (!(fn_8023F7B8(res) & 0x400000)) {
            fn_8000BC20(an);
            fn_8023F7EC(res, 0x400000);
        }
    }
    return an;
}

/* GAnim_GetEx */
GAnim* fn_8000BDB0(void* res, u32 x) {
    GAnim* an;
    if (res == NULL) {
        return NULL;
    }
    an = fn_8023F1A4(res, x);
    if (!(fn_8023F7B8(res) & 0x400000)) {
        fn_8000BC20(an);
        fn_8023F7EC(res, 0x400000);
    }
    return an;
}

/* GAnim_Release */
void fn_8000BE20(GAnim* an) {
    fn_8023F1A8(an);
}

/* GActor_GetAnimLayers */
s32 fn_8000BE24(GActor* a, GLayer* out) {
    s32 n = 0;
    for (; a != NULL; a = a->child) {
        out[n].actor = a;
        out[n].anim = fn_80007F10(a);
        out[n].cur = out[n].anim->events;
        out[n].idx = 0;
        n++;
    }
    return n;
}

/* GAnim_PopNextEvents: finds the earliest pending event frame over all layers
 * and pops the events at that frame into out[]. Returns the frame or -1. */
s32 fn_8000BEA8(s32 n, GLayer* layers, GEvent** out) {
    s32 i;
    GLayer* l;
    GEvent* e;
    s32 best;
    best = 10000;
    l = layers;
    for (i = 0; i < n; i++, l++) {
        e = l->cur;
        if (e != NULL && e->frame < best) {
            best = e->frame;
        }
    }
    if (best == 10000) {
        return -1;
    }
    for (i = 0; i < n; i++, layers++, out++) {
        if (layers->cur == NULL || best != layers->cur->frame) {
            *out = NULL;
        } else {
            *out = layers->cur;
            layers->cur++;
            if (++layers->idx == layers->anim->nEvents) {
                layers->cur = NULL;
            }
        }
    }
    return best;
}
