#ifndef RN_8025EEF0_WAR_RECORD_H
#define RN_8025EEF0_WAR_RECORD_H
/* War record screen (8027E884-8027F9B0): storage of its row vector. Names guessed. Only files of this unit include it. */
#include "game/rN_8025EEF0/calls.h"

extern "C" {
extern char __files[];                               /* FILE table; +0xA0 is stderr */
int fn_80290B48(void* file, const char* fmt, ...);   /* fprintf */
void fn_80291BD0(void);                              /* abort */
void* fn_80079150(u32 size);                         /* operator new */
}

/* Room for `count` rows of 8 bytes: shared by the vector's growth (fn_8027F368) and its reserve (fn_8027F84C).
 * Not static: the string literal of such an inline is one writable object behind the unit's other data (0x80392A48), shared
 * by both users. It is weak and named after the function, so the name must be unique in the link. */
inline void* warRecordAlloc(u32 count) {
    void* mem = fn_80079150(count * 8);
    if (mem == 0) {
        fn_80290B48(__files + 0xA0, "Memory allocation failure");
        fn_80291BD0();
    }
    return mem;
}

#endif
