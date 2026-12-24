/* EXACT (round m8): fn_80120F50, fn_80121080. Lever: hand-expanded flags `r`/`mid` as function-level locals; declaration order (mid, r, v) puts r in r3 and mid in r4. */
/* Laguz transform sprite ids at middle gauge, 80120F50 and 80121080. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int fn_8011B77C(void*, void*);
extern void* fn_8010B1D8(void*);
extern void* lbl_804CA5C4;
extern void* lbl_804CA4EC;
static inline BOOL GaugeMid(Unit* u) {
    s8 v = u->gauge;
    return v >= 15 && v < 30;
}
static inline BOOL IsLaguz(Unit* u) {
    int mid;
    BOOL r;
    s8 v;
    if (!fn_8011B77C(u->skills, lbl_804CA5C4)) {
        r = 0;
    } else {
        r = 1;
        mid = 0;
        v = u->gauge;
        if (v >= 15 && v < 30) mid = 1;
        if (!mid && u->gauge < 30) r = 0;
    }
    return r;
}
/* The TU's string pool is .rodata, lbl_80369010; its first four strings belong to earlier functions
   (the TU generator drops this helper). */
#pragma pool_strings on
#pragma readonly_strings on
const char* pool_120f50(int i) {
    return i == 0 ? "PID_SOTHE" : i == 1 ? "gf_gameover" : i == 2 ? "NOBTL_" : "FE10PersonGrowth";
}
static inline int HeroId(Unit* u, int a, int b, int c, int d) {
    Person* p = u->person;
    if (p == fn_8010B1D8((void*)"PID_RIEUSION")) {
        return fn_8011B77C(u->skills, lbl_804CA4EC) ? b : a;
    }
    p = u->person;
    if (p == fn_8010B1D8((void*)"PID_LEARNE")) {
        fn_8011B77C(u->skills, lbl_804CA4EC);
        return c;
    }
    p = u->person;
    if (p == fn_8010B1D8((void*)"PID_RAFIEL")) {
        fn_8011B77C(u->skills, lbl_804CA4EC);
        return d;
    }
    return a;
}
int fn_80120F50(Unit* u) {
    if (!IsLaguz(u)) {
        return -1;
    }
    return HeroId(u, 0x42, 0x44, 0x43, 0x44);
}
int fn_80121080(Unit* u) {
    if (!IsLaguz(u)) {
        return -1;
    }
    return HeroId(u, 0x45, 0x47, 0x46, 0x47);
}
}
