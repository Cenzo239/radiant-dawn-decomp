/* AI: rating of the battle that fn_800269E4 has set up in lbl_803C8E80 (names guessed): the damage that the unit does minus
 * the damage that it takes, each with a weight of its AI profile (bytes 5 and 0xB), and 50 more if the target falls, 50 less
 * if the unit does. The flags of the forecast, 1: the unit can fall, 2: the target can, 4 / 8: no damage by the target / by
 * the unit, are left in the candidate (AiBest 0xC). */
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int fn_801586C8(void *, void *, int *, int *, void *);
#else
s32 fn_801586C8(void *attacker, void *target, s32 *dealt, s32 *taken, s32 adj);
#endif
extern u8 lbl_803C8E80[0x1648];

s32 fn_80158820(s8 *profile, s8 *cand) {
    s32 dealt;
    s32 taken;
    s32 fl;
    s32 r;

    r = 0;
    fl = fn_801586C8(lbl_803C8E80, lbl_803C8E80 + 0x4A0, &dealt, &taken, 0);
    if (fl & 1) {
        r = -50;
    }
    if (fl & 2) {
        r += 50;
    }
    if (fl & 4) {
        r += dealt;
    }
    if (fl & 8) {
        r -= taken;
    }
    if (cand != NULL) {
        M2C_FIELD(cand, u8 *, 0xC) = (u8) (M2C_FIELD(cand, u8 *, 0xC) | fl);
    }
    if (profile != NULL) {
        dealt = (s32) (0.03125f * ((f32) dealt * (f32) (s8) M2C_FIELD(profile, u8 *, 5)));
        taken = (s32) (0.03125f * ((f32) taken * (f32) (s8) M2C_FIELD(profile, u8 *, 0xB)));
    }
    return r + (dealt - taken);
}
