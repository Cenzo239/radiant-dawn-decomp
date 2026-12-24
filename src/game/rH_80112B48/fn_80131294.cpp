/* The process that plays a camera script, and fn_80131294, which adds a key to the running one. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on
extern "C" {
extern void* fn_80083B84(void*);
#if TARGET_PC /* the port takes the script from the dtk split */
extern u8 lbl_80385E68[];
#else
extern void fn_80130EB4(void*);
extern void fn_80131290(void);
struct Evs;
extern void fn_80130EB8(Evs*);
/* 0x1008 ends another process of the same script, 0x2003 name, 0x2004 end callback, 0x1001 label (upper half its number),
   0x201A call every frame. The keys are collected at label 0; fn_8013067C and fn_80130EB8 go to 10 to play them and back to 0
   when they are over. */
#pragma push
#pragma pool_strings off /* the name is an object of its own, not part of the functions' pool */
void* lbl_80385E68[12] = {
    (void*)0x1008,
    (void*)0x2003, (void*)"E_EventCamera",
    (void*)0x2004, (void*)fn_80130EB4,
    (void*)0x1001,
    (void*)0x201A, (void*)fn_80131290,
    (void*)0x000A1001,
    (void*)0x201A, (void*)fn_80130EB8,
    0,
};
#pragma pop
#endif
struct Ev { u8 kind; s16 key; Vec v; u32 d; };
struct Fx { u8 pad0[0x40]; Ev* ev; u8 n; };
static inline void AddEv(Fx* s, u8 k, int t, Vec v, u32 d) {
    s->ev[s->n].kind = k;
    s->ev[s->n].key = (f32)t / 16.666666f;
    s->ev[s->n].v = v;
    s->ev[s->n].d = d;
    s->n++;
}
static inline Vec MkV(f32 x, f32 y, f32 z) { Vec v; v.x = x; v.y = y; v.z = z; return v; }
void fn_80131294(u8 k, int t, u32 d, f32 x, f32 y, f32 z) {
    Fx* s = (Fx*)fn_80083B84(lbl_80385E68);
    if (s) {
        AddEv(s, k, t, MkV(x, y, z), d);
    }
}
}
