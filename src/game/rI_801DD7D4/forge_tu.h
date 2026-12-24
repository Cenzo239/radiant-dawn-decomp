#ifndef RI_FORGE_TU_H
#define RI_FORGE_TU_H
/* The forge shop's item lists and the card selector: what the files of one original translation unit share
   (0x802167C8..0x8021D0BC, its weak functions follow up to 0x8021D964). Only this unit's files include it.

   Its string literals are pooled into one read-only object, lbl_80371974 (0x20C bytes). */
#pragma pool_strings on
#pragma readonly_strings on

/* One row of an item list. A list has six weapon kinds of ten rows each, from the file "FSHOP_ITEMS_<chapter>" or, without
   it, from the built-in table lbl_803715F0. */
struct ForgeRow {
    const char* kind;     /* message id of the weapon kind (MIK_) */
    const char* material; /* message id of what it is made of (MDV_) */
    const char* item;     /* item id, null when the shop has no such weapon */
};

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
   its original offset in every file that includes this header. No function of the unit uses the three MESS_FORGE_
   strings after the cursor sound nor the basic_string messages: the original link dropped the code that did. */
#ifdef __cplusplus
extern "C"
#endif
void ForgeListStrPool(const char** p) {
    p[0] = "FSHOP_ITEMS_%s";
    p[1] = "xwp/";
    p[2] = "forge/";
    p[3] = "_b.cmp";
    p[4] = "_b.g";
    p[5] = "_b.gs";
    p[6] = "_b.tpl";
    p[7] = "SFX_SYS_CURSOR_WINDOW_MOVE1";
    p[8] = "MESS_FORGE_KIND";
    p[9] = "MESS_FORGE_POINT";
    p[10] = "MESS_FORGE_ABLE";
    p[11] = "MESS_SHOPINFO_NUM";
    p[12] = "#E%s"; /* 0x93, fn_80217DF8 uses this offset */
    p[13] = "MESS_FORGE_INITIAL_PARAM";
    p[14] = "MP_POW";
    p[15] = "MP_HIT";
    p[16] = "MP_CRIT";
    p[17] = "MP_WGT";
    p[18] = "MESS_SHOPINFO_GOLD";
    p[19] = "MESS_FORGE_COLOR";
    p[20] = "MMM_DECIDE";
    p[21] = "MMM_GOBACK";
    p[22] = "SFX_SYS_ALLOT_EVENT_EXP1";
    p[23] = "EID_STATUS";
    p[24] = "EID_ARROW2";
    p[25] = "MESS_FSHOP_COININFO";
    p[26] = "\x81""|\x81""|\x81""|"; /* three full-width dashes */
    p[27] = "MESS_SHOPINFO_CHIP";
    p[28] = "\x81""|\x81""|"; /* two full-width dashes */
    p[29] = "MESS_SHOPINFO_HAVE";
    p[30] = "FSHOP_CARD_DATA";
    p[31] = "%s  #C%02x+%2d";
    p[32] = "%s  ---";
    p[33] = "MIID_COIN";
    p[34] = "basic_string::reserve length_error";
    p[35] = "basic_string: out_of_range";
    p[36] = "basic_string: length_error";
}
#endif

#endif
