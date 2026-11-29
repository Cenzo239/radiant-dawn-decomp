#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

extern "C" {
extern void* lbl_804CA5A8;
extern void* fn_8012759C(void* u);
extern int fn_800F002C(void*, int);
extern int fn_80007630(void*, const char*);
extern int fn_8011B77C(void*, void*);

/* the unit's strings: one readonly pool at lbl_80367BA4 (0x74 bytes, shared with fn_800F3360.c/fn_800F35AC.cpp),
   reached through the label with the offset, the string in a comment */
extern "C" char lbl_80367BA4[];
#pragma pool_strings on
void pool_7ba4() {
    const char* volatile s;
    s = lbl_80367BA4 /* "zmap/common.tpl" */; /* 0x0 */
    s = lbl_80367BA4 + 0x10 /* "" */; /* 0x10 */
    s = lbl_80367BA4 + 0x11 /* "AID_DUMMY" */; /* 0x11 */
    s = lbl_80367BA4 + 0x1B /* "sw" */; /* 0x1b */
    s = lbl_80367BA4 + 0x1E /* "sp" */; /* 0x1e */
    s = lbl_80367BA4 + 0x21 /* "ja" */; /* 0x21 */
    s = lbl_80367BA4 + 0x24 /* "ax" */; /* 0x24 */
    s = lbl_80367BA4 + 0x27 /* "ha" */; /* 0x27 */
    s = lbl_80367BA4 + 0x2A /* "bw" */; /* 0x2a */
    s = lbl_80367BA4 + 0x2D /* "ar" */; /* 0x2d */
    s = lbl_80367BA4 + 0x30 /* "rd" */; /* 0x30 */
    s = lbl_80367BA4 + 0x33 /* "bg" */; /* 0x33 */
    s = lbl_80367BA4 + 0x36 /* "ex" */; /* 0x36 */
    s = lbl_80367BA4 + 0x39 /* "long" */; /* 0x39 */
    s = lbl_80367BA4 + 0x3E /* "short" */; /* 0x3e */
    s = lbl_80367BA4 + 0x44 /* "m_haze" */; /* 0x44 */
    s = lbl_80367BA4 + 0x4B /* "m_haze1" */; /* 0x4b */
    s = lbl_80367BA4 + 0x53 /* "m_haze2" */; /* 0x53 */
    s = lbl_80367BA4 + 0x5B /* "m_light1" */; /* 0x5b */
    s = lbl_80367BA4 + 0x64 /* "\x8d""\\\x82""\xa6""" */; /* 0x64 */
    s = lbl_80367BA4 + 0x69 /* "\x8e""\x80""\x96""S" */; /* 0x69 */
    s = lbl_80367BA4 + 0x6E /* "root" */; /* 0x6e */
    s = lbl_80367BA4 + 0x10 /* "" */; /* 0x73 */
}

static inline void AddJ(MapUnit* m, void* mdl, const char* s) {
    int k = fn_80007630(mdl, s);
    if (k >= 0) {
        int i;
        for (i = 0; i < 10; i++) {
            if (m->joints[i] < 0) break;
            if (k == m->joints[i]) return;
        }
        m->joints[m->nJoints++] = k;
    }
}
static inline void ClrF(void* mdl, u32 f) {
    u32* q = (u32*)mdl;
    if (q) *q &= ~f;
}
void fn_800F5090(MapUnit* m) {
    if (m->flags & 2) {
        int w;
        void* mdl = m->model;
        w = m->unkD8 >= 0 ? m->unkD8 : fn_800F002C(fn_8012759C(m), 0);
        {
            int i;
            m->nJoints = 0;
            for (i = 0; i < 10; i++) m->joints[i] = -1;
        }
        if (w != 1) AddJ(m, mdl, lbl_80367BA4 + 0x1B /* "sw" */);
        if (w != 2) AddJ(m, mdl, lbl_80367BA4 + 0x1E /* "sp" */);
        if (w != 3) AddJ(m, mdl, lbl_80367BA4 + 0x21 /* "ja" */);
        if (w != 4) AddJ(m, mdl, lbl_80367BA4 + 0x24 /* "ax" */);
        if (w != 5) AddJ(m, mdl, lbl_80367BA4 + 0x27 /* "ha" */);
        if (w != 6) {
            AddJ(m, mdl, lbl_80367BA4 + 0x2A /* "bw" */);
            AddJ(m, mdl, lbl_80367BA4 + 0x2D /* "ar" */);
        }
        if (w != 7) AddJ(m, mdl, lbl_80367BA4 + 0x30 /* "rd" */);
        if (w != 8) AddJ(m, mdl, lbl_80367BA4 + 0x33 /* "bg" */);
        if (m->flags & 0x800) {
            AddJ(m, mdl, lbl_80367BA4 + 0x1B /* "sw" */);
            AddJ(m, mdl, lbl_80367BA4 + 0x1E /* "sp" */);
            AddJ(m, mdl, lbl_80367BA4 + 0x21 /* "ja" */);
            AddJ(m, mdl, lbl_80367BA4 + 0x24 /* "ax" */);
            AddJ(m, mdl, lbl_80367BA4 + 0x27 /* "ha" */);
            AddJ(m, mdl, lbl_80367BA4 + 0x2A /* "bw" */);
            AddJ(m, mdl, lbl_80367BA4 + 0x2D /* "ar" */);
            AddJ(m, mdl, lbl_80367BA4 + 0x30 /* "rd" */);
            AddJ(m, mdl, lbl_80367BA4 + 0x33 /* "bg" */);
            AddJ(m, mdl, lbl_80367BA4 + 0x36 /* "ex" */);
        }
        if (fn_8011B77C((u8*)m + 0x12c, lbl_804CA5A8)) {
            AddJ(m, mdl, lbl_80367BA4 + 0x39 /* "long" */);
        } else {
            AddJ(m, mdl, lbl_80367BA4 + 0x3E /* "short" */);
        }
        ClrF(m->model, 0x10);
        ClrF(m->model, 8);
        ClrF(m->model, 0x20);
        m->flags &= ~0xE010;
    }
}
}
