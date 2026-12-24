#include "game/rE_800E5DE4/mapunit.h"
#include "game/rE_800E5DE4/u_800F201C.h"
#pragma auto_inline off

extern "C" {
extern void* fn_80007F3C(void*);
#if TARGET_PC
extern FE10_PROTO void fn_80014E24(void*, const char*, void*, p32arg);
#else
extern void fn_80014E24(void*, const char*, void*, int);
#endif
extern void fn_80014F64(void*, const char*, void*);
#if TARGET_PC
extern FE10_PROTO struct GEntry20 * fn_80008110(void*, const char*);
#else
extern int fn_80008110(void*, const char*);
#endif
extern void fn_800FB9D0(void* m, void* b, void* a, void* t);
extern void fn_800FBC90(void* m, void* b, void* c, void* d);
extern void* fn_800F0AF4(int);
extern void* fn_800F0B04(const char*);
extern char* fn_800F416C(MapUnit*);
extern void* fn_8012759C(MapUnit*);
extern int fn_800F002C(void*, int);
extern void* fn_800F0CBC(void*, int, int);
#if TARGET_PC
extern FE10_PROTO ptr32<void> fn_8023F8EC(void*);
#else
extern void* fn_8023F8EC(void*);
#endif

static inline void* Data(MapUnit* m) {
    char* s;
    void* r;
    if (m->unkDA >= 0) {
        return fn_800F0AF4(m->unkDA);
    }
    s = fn_800F416C(m);
    if (s == 0 || *s == 0) {
        return fn_800F0B04("AID_DUMMY");
    }
    r = fn_800F0B04(s);
    if (r == 0) {
        r = fn_800F0B04("AID_DUMMY");
    }
    return r;
}
static inline int Weapon(MapUnit* m) {
    return m->unkD8 >= 0 ? m->unkD8 : fn_800F002C(fn_8012759C(m), 0);
}
#pragma use_lmw_stmw on
void fn_800F634C(MapUnit* m) {
    Model* mdl = (Model*)m->model;
    void* a = fn_80007F3C(mdl);
    void* p;
    fn_80014E24(a, 0, fn_800FB9D0, 1);
    if (fn_80008110(mdl, "m_haze")) {
        fn_80014E24(a, "m_haze1", fn_800FBC90, 1);
        fn_80014E24(a, "m_haze2", fn_800FBC90, 1);
        fn_80014E24(a, "m_light1", fn_800FBC90, 1);
        fn_80014F64(a, "m_haze1", fn_800FB9D0);
        fn_80014F64(a, "m_haze2", fn_800FB9D0);
        fn_80014F64(a, "m_light1", fn_800FB9D0);
        {void* b=0;
        p = fn_800F0CBC(Data(m), Weapon(m), 0);
        if (p) {
            b = fn_8023F8EC(p);
        }
        mdl->unk84 = b;}
    }
    mdl->owner = m;
}
#pragma use_lmw_stmw off
}
