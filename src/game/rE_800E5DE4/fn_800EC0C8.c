#include "game/rE_800E5DE4/evproc.h"
#pragma auto_inline off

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

#define OUCH "\x8d""\\\x82""\xa6""" /* 0xca */

#pragma use_lmw_stmw on
void fn_800EC0C8(BtlProc* p) {
    void* a = HandleActor(fn_801D0784(p->unk30, 0));
    void* b = HandleActor(fn_801D0784(p->unk30, 1));
    void* c = HandleActor(fn_801D0784(p->unk30, 2));
    fn_80102C6C(a, OUCH, 0x10, 0, (int)p);
    if (b) {
        fn_8010301C(a, b, 0x18, 0, p);
        fn_8010301C(b, a, 0x18, 0, p);
        fn_80102C6C(b, OUCH, 0x10, 0, (int)p);
        if (c) {
            fn_8010301C(c, b, 0x18, 0, p);
            fn_80102C6C(c, OUCH, 0x10, 0, (int)p);
        }
    }
}
