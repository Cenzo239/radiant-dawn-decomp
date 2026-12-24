#include "game/rC_8004BE18/decls.h"
#pragma use_lmw_stmw on

/* The strings of 8 bytes or less of the menus and commands of the map, .sdata 0x804CA0D0-0x804CA2C0. The longer ones are
 * in u_8004C4C4.h, which explains the message ids and why one unit owns them all.
 *
 * lbl_804CA21C has to be a literal of its function: it has 5 bytes and lies at 4 mod 8, but labels.h declares an array of
 * 8 bytes, which the compiler puts at a multiple of 8. So the others are defined in front of that function and behind it. */
#if !TARGET_PC

/* ---- .sdata 0x804CA0D0-0x804CA21C ---- */

/* Menus */
char lbl_804CA0D0[] = "MC_DS3";  /* fn_8004B2A8: caption of the skills to drop, last line first */
char lbl_804CA0D8[] = "MC_DS2";
char lbl_804CA0E0[] = "MC_DS1";
char lbl_804CA0E8[] = "MC_D3";   /* fn_8004B3AC: caption of the items to give up */
char lbl_804CA0F0[] = "MC_D2";
char lbl_804CA0F8[] = "MC_D1";
char lbl_804CA100[] = "MC_W3";   /* the same, when there is a convoy */
char lbl_804CA108[] = "MC_W2";
char lbl_804CA110[] = "MC_W1";
char lbl_804CA118[] = "MW_ST4";  /* fn_8004C2EC: why the item under the cursor cannot be stolen */
char lbl_804CA120[] = "MW_ST3";
char lbl_804CA128[] = "MW_ST2";
char lbl_804CA130[] = "MW_ST1";
char lbl_804CA138[] = "MC_S3";   /* fn_8004B590: caption of the items to steal */
char lbl_804CA140[] = "MC_S2";
char lbl_804CA148[] = "MC_S1";
char lbl_804CA150[] = "MD_ST1";  /* fn_8004B648 */
char lbl_804CA158[] = "MD_ST2";  /* fn_8004B640 */
char lbl_804CA160[] = "M_ASK_N"; /* fn_8004C464 */
char lbl_804CA168[] = "M_ASK_N"; /* fn_8004C4A4 */
char lbl_804CA170[] = "M_ASK_Y"; /* fn_8004C4BC */
char lbl_804CA178[] = "MD_INTR"; /* fn_8004B688 */
char lbl_804CA180[] = "MD_RA";   /* fn_8004B704: MMM_ZOEN */
char lbl_804CA188[] = "MD_EA";   /* fn_8004B744: MMM_ESC */
char lbl_804CA190[] = "MD_EA2";  /* fn_8004B73C */
char lbl_804CA198[] = "MD_AA";   /* fn_8004B784: MMM_ARR */
char lbl_804CA1A0[] = "MD_A2";   /* fn_8004B77C */
char lbl_804CA1A8[] = "MD_CA";   /* fn_8004B7C4: MMM_CONQ */
char lbl_804CA1B0[] = "MD_A2";   /* fn_8004B7BC */
char lbl_804CA1B8[] = "M_ASK_N"; /* fn_8004C4FC */
char lbl_804CA1C0[] = "M_ASK_Y"; /* fn_8004C610 */
char lbl_804CA1C8[] = "MD_DA";   /* fn_8004B7F0: MMM_IDROP */

/* Commands for an item of the unit */
char lbl_804CA1D0[] = "MW_IPD";  /* fn_8004C6D0: MMM_IDROP */
char lbl_804CA1D8[] = "MW_ISTR"; /* fn_8004C820: MMM_ITRADE */
char lbl_804CA1E0[] = "MW_IPTR";
char lbl_804CA1E8[] = "MW_IPR";  /* fn_8004CA34: MMM_IDEQUIP */

/* Commands of the unit. Some ids have a word in Shift-JIS */
char lbl_804CA1F0[8] = "M\x97\x8E\x90\xCE";      /* fn_8004D8CC: falling rocks */
char lbl_804CA1F8[8] = "MH\x97\x8E\x90\xCE";     /* fn_8004D8C4 */
char lbl_804CA200[8] = "MH\x89\x48\x82\xCE";     /* fn_8004D974: MMM_FLUTTER */
char lbl_804CA208[8] = "M\x99\xF4\x9A\x4B";      /* fn_8004DE38: howl */
char lbl_804CA210[8] = "MH\x99\xF4\x9A\x4B";     /* fn_8004DE30 */
char lbl_804CA218[4] = "M\x93\x56";              /* fn_8004E068: sky */

#endif

extern "C" const char* fn_8004E060(void) {
    return fn_800D0864("MH\x93\x56"); /* lbl_804CA21C */
}

#if !TARGET_PC

/* ---- .sdata 0x804CA224-0x804CA2C0 ---- */

char lbl_804CA224[4] = "M\x92\x6E";              /* fn_8004E298: earth */
char lbl_804CA228[8] = "MH\x92\x6E";             /* fn_8004E290 */
char lbl_804CA230[] = "MH_MMRF"; /* fn_8004E500: MMM_ZOEN */
char lbl_804CA238[] = "MH_MMCR"; /* fn_8004EB74: MMM_CRECV */
char lbl_804CA240[] = "MH_MMCS"; /* fn_8004EDB8: MMM_CSEND */
char lbl_804CA248[] = "MID_Rod"; /* fn_8004F014 */
char lbl_804CA250[] = "MMM_ROD"; /* fn_8004F004 */
char lbl_804CA258[8] = "\x8F\xF1\x89\x42\x82\xB7"; /* fn_8004EE04: hide "staff" */
char lbl_804CA260[] = "MH_MMT2"; /* fn_8004F990: MMM_TACKLE2 */
char lbl_804CA268[] = "MH_MMT1"; /* fn_8004FBCC: MMM_TACKLE1 */
char lbl_804CA270[] = "MMM_SH";  /* fn_8004FED4 */
char lbl_804CA278[] = "MH_MMSH"; /* fn_8004FECC */
char lbl_804CA280[] = "MH_MMI";  /* fn_80050DD0: MMM_ITEM */
char lbl_804CA288[] = "MW_TALK"; /* fn_80050F54: MMM_TALK */
char lbl_804CA290[] = "MH_DOOR"; /* fn_80051560 */
char lbl_804CA298[] = "MW_DOOR"; /* fn_80051558 */
char lbl_804CA2A0[] = "MH_TBOX"; /* fn_80051574 */
char lbl_804CA2A8[] = "MW_TBOX"; /* fn_80051408 */
char lbl_804CA2B0[] = "MMM_ESC"; /* fn_800519BC */
char lbl_804CA2B8[] = "MMM_ARR"; /* fn_80051BE8 */

#endif

extern "C" const char* fn_8004E068(void) {
    return fn_800D0864(lbl_804CA218);
}

extern "C" int fn_8004E070(void) {
    fn_800453B4(&lbl_803CA870, 0x23);
    return 0x5;
}
