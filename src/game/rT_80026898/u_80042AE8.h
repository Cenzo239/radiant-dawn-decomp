#ifndef RT_U_80042AE8_H
#define RT_U_80042AE8_H

/* The read-only strings of the battle map's main file (0x80042AE8-0x80044B60), .rodata 0x80361628-0x80361740 in the
   original order. C and C++ files share this header, so it uses the basic types only. It defines data: only files whose
   functions are all in that link unit may include it. */

/* The strings of the functions, which the compiler pools into one object (lbl_80361684). */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC /* the port takes the data objects from the dtk split */
#ifdef __cplusplus
extern "C" {
#endif

/* Process names, in the order in which the scripts of fn_80044530.cpp use them: the first three and the last are the
   scripts' own, the other two are tokens of the turn events, which the main script ends. */
extern const char lbl_80361628[] = "E_BMapBGMCtrl";
extern const char lbl_80361638[] = "E_BMapBGMWaitOpening";
extern const char lbl_80361650[] = "E_BMapMain";
extern const char lbl_8036165C[] = "E_TurnToken";
extern const char lbl_80361668[] = "E_TurnAToken";
extern const char lbl_80361678[] = "E_BMapHeap";

/* Not game code (dead-stripped at link time): the pooled strings in their original order, so that each one has its
   original offset in every file that includes this header. */
#pragma push
#pragma force_active off
void fe10_pool_order_80042AE8(const char** p) {
    p[0] = "PID_IKE";                  /* 0x00 fn_800437D0 */
    p[1] = "E_TutEvent";               /* 0x08 fn_80043E50 */
    p[2] = "BGM_LEARN1";               /* 0x13 */
    p[3] = "gf_complete";              /* 0x1E */
    p[4] = "SFX_FF_ITEM_GET1";         /* 0x2A */
    p[5] = "SFX_FF_ITEM_LOST1";        /* 0x3B */
    p[6] = "gf_gameover";              /* 0x4D fn_80044284 */
    p[7] = "BMAP_MEM";                 /* 0x59 fn_80044654 */
    p[8] = "zmap/always/dispos_c.bin"; /* 0x62 */
    p[9] = "zmap/common.cmp";          /* 0x7B */
    p[10] = "BMAP_FILE";               /* 0x8B */
    p[11] = "Opening";                 /* 0x95 fn_80044924 */
    p[12] = "_2";                      /* 0x9D */
    p[13] = "_3";                      /* 0xA0 */
    p[14] = "_4";                      /* 0xA3 */
    p[15] = "BMAP_HEAP_FREE";          /* 0xA6 fn_80044A34 */
}
#pragma pop

#ifdef __cplusplus
}
#endif
#endif

#endif
