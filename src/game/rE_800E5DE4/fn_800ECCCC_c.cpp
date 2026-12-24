#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct BtlProc {
    u8 pad[0x34];
    Handle* h1;   /* 0x34 */
    u8 pad38[0xF];
    s8 b47;       /* 0x47 */
} BtlProc;

extern "C" {
#if TARGET_PC
extern FE10_PROTO char ** fn_801CE474(Handle*);
#else
extern BOOL fn_801CE474(Handle*);
#endif
extern GXColor fn_801125B4(void);
extern void fn_80103374(void*, GXColor, void*);
#if TARGET_PC
extern FE10_PROTO void fn_80102928(void*, s32, s32, s32, p32arg);
extern FE10_PROTO void fn_80102D70(void*, const char*, p32arg, p32arg);
#else
extern void fn_80102928(void*, s32, s32, s32, s32);
extern void fn_80102D70(void*, const char*, s32, s32);
#endif

/* Only the per-function check needs this helper: it puts the strings of the functions before into the
 * pool, in DOL order (lbl_803672A0). */
#pragma pool_strings on
#pragma readonly_strings on
void pool_72a0(void) {
    const char* volatile s;
    s = "SFX_BMP_DAMAGE_DOOR_FINISH1"; /* 0x0 */
    s = "SFX_BMP_DAMAGE_DOOR1"; /* 0x1c */
    s = "SFX_BMP_DAMAGE_FINISH1"; /* 0x31 */
    s = "SFX_BMP_DAMAGE_THRUST1"; /* 0x48 */
    s = "SFX_BMP_DAMAGE_UP1"; /* 0x5f */
    s = "SFX_BMP_DAMAGE_DOWN1"; /* 0x72 */
    s = "SFX_BMP_DAMAGE_SPECIAL2"; /* 0x87 */
    s = "SFX_BMP_DAMAGE_SPECIAL1"; /* 0x9f */
    s = "SFX_BMP_NO_DAMAGE1"; /* 0xb7 */
}

void fn_800ECCCC(BtlProc* p) {
    void* a = HandleActor(p->h1);
    if (fn_801CE474(p->h1)) {
        fn_80103374(a, fn_801125B4(), p);
    }
    fn_80102928(a, p->b47, 8, 0, 0);
    fn_80102D70(a, "\x8d""\\\x82""\xa6""", 4, 0);
}
}
