#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * fn_800E3810(char *, void *, ...);
#else
s8 * fn_800E3810();
#endif
void *fn_8009E554(const char *event, void *parent);

#pragma pool_strings on
#pragma readonly_strings on

/* Starts the event GrandFinale (called by the script "Finale", lbl_80381960). The function is here and not with its
 * neighbours in rD_8008E3B4/fn_8009A720.cpp because it is the first user of the string pool that fn_8009C52C uses. */
void *fn_8009C464(void *parent) {
    return fn_8009E554("GrandFinale", parent);
}

/* Starts the effect EID_FIN (called by the script "P_FIN", lbl_803819D8). */
void fn_8009C52C(s32 arg0) {
    s8 *temp_r3;
    s8 *temp_r3_2;

    temp_r3 = fn_800E3810("EID_FIN", arg0, "GrandFinale");
    if (temp_r3 != NULL) {
        temp_r3_2 = M2C_FIELD(temp_r3, s8 **, 0x30);
        M2C_FIELD(temp_r3_2, s32 *, 0x18) = (s32) (M2C_FIELD(temp_r3_2, s32 *, 0x18) | 4);
    }
}
