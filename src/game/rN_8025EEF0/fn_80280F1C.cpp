/* EXACT (round 23a): fn_80280F1C, from equiv/fn_80280F1C.cpp; fn_8017F68C declared with its real prototype (int mode first, from the CATALOG) and called in that order, and go() stores m4C before from */
/* (older header, kept for history)  symcheck: r21 review, flag was an artefact. fn_80280F1C: (a) 3 blocks: int-to-float conversion temporaries left
   in f2/f3 before fn_80253EE4(const char*, f32) (reads r3, f1); stores equal. See docs/SCHED_REVIEW.md. */
/* r19: copied from wip/fn_80280F1C.cpp; `sched` level (same instructions per basic block, order differs). */
/* NEAR MISS: 10 lines: float temporaries in the scroll helper differ by site. */
/* Clear record list: input */
#include "game/rN_8025EEF0/clear_record.h"

extern "C" {

f32 fn_8017F68C(int mode, f32 from, f32 to, f32 t, f32 d);
double fn_80295CF0(double a);

/* The screen's window archives by language ([1] = widescreen), and lbl_80392B18, the script of its process
   (fn_80282848 starts it): load the archive, set up, fade in, then fn_80280F1C each frame until it breaks, fade out. */
void fn_80280F1C(RecScr* o);
void fn_802811E8(RecScr* o);
void fn_80282720(void* p);
void fn_802827BC(void* p);
#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
const char* lbl_80392AE0[7][2] = {
    {"window/clearrecord.cms", "window/clearrecord_w_en.cms"},
    {"window/clearrecord_en.cms", "window/clearrecord_w_en.cms"},
    {"window/clearrecord_de.cms", "window/clearrecord_w_de.cms"},
    {"window/clearrecord_fr.cms", "window/clearrecord_w_fr.cms"},
    {"window/clearrecord_es.cms", "window/clearrecord_w_es.cms"},
    {"window/clearrecord_it.cms", "window/clearrecord_w_it.cms"},
    {"window/clearrecord_en.cms", "window/clearrecord_w_en.cms"},
};
void* lbl_80392B18[19] = {
    (void*)0x2003, (void*)"ClearRecordProc", (void*)0x2004, (void*)fn_802827BC,
    (void*)0x100A, (void*)0x201A, (void*)fn_80282720, (void*)0x200F, (void*)fn_802811E8, (void*)0x1104,
    (void*)0x22102, (void*)0xC8, (void*)0x1104,
    (void*)0x201A, (void*)fn_80280F1C,
    (void*)0x32102, (void*)0xC8, (void*)0x1104, 0,
};
#pragma pop
#endif

void fn_80280F1C(RecScr* o) {
/*P*/
    u32 pr;
    u32 held;
/*E*/
    o->m4E++;
    pr = lbl_804CB5B8->v48();
    held = lbl_804CB5B8->v3C();
    if ((pr & 0x400) || (pr & 0x800)) {
        clearRecPlayCancel();
        fn_80083B78(o);
        return;
    }
    if (o->m4D == 4) return;
    if (held & 0x800008) {
        if (o->m4C == 0) {
            if (pr & 0x800008) {
                s16 s = fn_80295CF0(o->m4D * 4);
                go(o, o->m4D - 4, s);
            }
        } else {
            go(o, o->m4C - 1, 4);
        }
    } else if (held & 0x400004) {
        if (o->m4C == o->m4D - 4) {
            if (pr & 0x400004) {
                s16 s = fn_80295CF0(o->m4D * 4);
                go(o, 0, s);
            }
        } else {
            go(o, o->m4C + 1, 4);
        }
    }
    if (o->t > 0) {
        o->cur = fn_8017F68C(0, o->from, o->to, o->tMax - o->t, o->tMax);
        o->t--;
    } else if (o->t == 0) {
        o->cur = o->to;
    }
}

}
