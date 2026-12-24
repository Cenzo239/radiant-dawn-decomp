/* Virtual functions of the five entries of the menu behind the commands Order (0x33) and Demand (0x34); the class
 * tables are lbl_8037D990, lbl_8037D9EC, lbl_8037DA48, lbl_8037DAA4 and lbl_8037DB00. For each entry: v58 the order it
 * gives, v10 the message id of the help line, v0C the one of the text, and v24 whether the entry is shown.
 * lbl_804CB3F8 is the command the menu was opened with. */
#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* The message ids: MM_ text, MH_ help line; then O for Order or D for Demand, and the letter of the entry. In the
 * original they are the literals of inline functions, which the compiler lays out last one first in each class. */
char lbl_804CA2C0[6] = "MM_DS";
char lbl_804CA2C8[6] = "MM_OS";
char lbl_804CA2D0[6] = "MH_DS";
char lbl_804CA2D8[6] = "MH_OS";
char lbl_804CA2E0[6] = "MM_DM";
char lbl_804CA2E8[6] = "MM_OM";
char lbl_804CA2F0[6] = "MH_DM";
char lbl_804CA2F8[6] = "MH_OM";
char lbl_804CA300[6] = "MM_DN";
char lbl_804CA308[6] = "MM_ON";
char lbl_804CA310[6] = "MH_DN";
char lbl_804CA318[6] = "MH_ON";
char lbl_804CA320[6] = "MM_DE";
char lbl_804CA328[6] = "MH_DE";
char lbl_804CA330[6] = "MM_OF";
char lbl_804CA338[6] = "MH_OF";
#endif

extern "C" int fn_800526C8(void) {
    return 0x4;
}

extern "C" const char* fn_800526D0(void) {
    if (lbl_804CB3F8 == 0x33) {
        return fn_800D0864(lbl_804CA2D8);
    }
    return fn_800D0864(lbl_804CA2D0);
}

extern "C" const char* fn_800526EC(void) {
    if (lbl_804CB3F8 == 0x33) {
        return fn_800D0864(lbl_804CA2C8);
    }
    return fn_800D0864(lbl_804CA2C0);
}

extern "C" int fn_80052708(void) {
    return 0x3;
}

extern "C" const char* fn_80052710(void) {
    if (lbl_804CB3F8 == 0x33) {
        return fn_800D0864(lbl_804CA2F8);
    }
    return fn_800D0864(lbl_804CA2F0);
}

extern "C" const char* fn_8005272C(void) {
    if (lbl_804CB3F8 == 0x33) {
        return fn_800D0864(lbl_804CA2E8);
    }
    return fn_800D0864(lbl_804CA2E0);
}

extern "C" int fn_80052748(void) {
    return 0x0;
}

extern "C" const char* fn_80052750(void) {
    if (lbl_804CB3F8 == 0x33) {
        return fn_800D0864(lbl_804CA318);
    }
    return fn_800D0864(lbl_804CA310);
}

extern "C" const char* fn_8005276C(void) {
    if (lbl_804CB3F8 == 0x33) {
        return fn_800D0864(lbl_804CA308);
    }
    return fn_800D0864(lbl_804CA300);
}

extern "C" int fn_80052788(void) {
    return lbl_804CB3F8 == 0x34 ? 0 : 3;
}

extern "C" int fn_800527A8(void) {
    return 0x1;
}

extern "C" const char* fn_800527B0(void) {
    return fn_800D0864(lbl_804CA328);
}

extern "C" const char* fn_800527B8(void) {
    return fn_800D0864(lbl_804CA320);
}

extern "C" int fn_800527C0(void) {
    return lbl_804CB3F8 == 0x33 ? 0 : 3;
}

extern "C" int fn_800527E0(void) {
    return 0x2;
}

extern "C" const char* fn_800527E8(void) {
    return fn_800D0864(lbl_804CA338);
}

extern "C" const char* fn_800527F0(void) {
    return fn_800D0864(lbl_804CA330);
}
