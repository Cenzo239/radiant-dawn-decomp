#ifndef RC_8004BE18_U_8004C4C4_H
#define RC_8004BE18_U_8004C4C4_H

/* The strings with more than 8 bytes of the menus and commands of the map, .data 0x8037D268-0x8037D8A0. The shorter ones,
 * .sdata 0x804CA0D0-0x804CA2C0, are in fn_8004E060.cpp.
 *
 * They belong to the inline virtual functions of the classes whose tables are in rB_8002E1C4/fn_8004B870.cpp and lie about
 * in the order of those classes, not in the order of the functions: the strings of 22 link units are mixed. One unit,
 * 0x8004C4C4-0x80051EFC, owns them all, so this header is included by fn_8004C6D0.cpp and by no other file. Everybody
 * else declares the labels (labels.h for this region).
 *
 * MMM_* is the message id of the text of a command, MH_* the one of its help text, MW_* the one of the window that says
 * why a grey command does not work, MD_* and MNT_* the one of a question, M_ASK_* the one of its answers, MC_* the one of
 * a caption. The names in Shift-JIS that end in "kakusu" (hide) are event flags: while the flag is set, its command is
 * not in the menu (flagExists in decls.h).
 *
 * The run goes on with lbl_8037D8A0 (0x98), which is not defined in C: besides names of sounds and classes it holds the
 * help text of the base class of the entries (text of the game). */

#if !TARGET_PC

/* ---- .data 0x8037D268-0x8037D8A0 ---- */

/* Menus */
char lbl_8037D268[] = "MNT_PRES";           /* fn_8004B338: question before a skill is dropped, with the skill's name */
char lbl_8037D274[] = "#K#P%03X#k%s";       /* its icon and its name */
char lbl_8037D284[] = "MNT_POSTDSKL";       /* fn_8004B32C */
char lbl_8037D294[] = "MNT_PREI";           /* fn_8004B4B0: question before an item is given up, with the item's name */
char lbl_8037D2A0[] = "#P%03X%s";
char lbl_8037D2AC[] = "MNT_POSTDROP";       /* fn_8004B464 */
char lbl_8037D2BC[] = "MNT_POSTSEND";       /* the same, when there is a convoy */
char lbl_8037D2D0[] = "SFX_SYS_SELECT4";    /* fn_8004B568: the item list of the Hammerne staff */
char lbl_8037D2E0[] = "MD_INTR_N";          /* fn_8004B688 */
char lbl_8037D2F0[] = "SFX_SYS_SELECT1";    /* fn_8004C4C4: "no" to dropping an item */

/* Commands for an item of the unit */
char lbl_8037D300[] = "MMM_IDROP";          /* fn_8004C7FC */
char lbl_8037D30C[] = "MH_MMIDROP";         /* fn_8004C7F0 */
char lbl_8037D318[] = "MMM_IDEQUIP";        /* fn_8004CBA4 */
char lbl_8037D324[] = "MH_MMIRM";           /* fn_8004CB98 */
char lbl_8037D330[] = "SFX_SYS_EQUIP_OFF1"; /* fn_8004CA34 */
char lbl_8037D344[] = "MMM_IEQUIP";         /* fn_8004CD08 */
char lbl_8037D350[] = "MH_MMIEQ";           /* fn_8004CCFC */
char lbl_8037D35C[] = "SFX_SYS_EQUIP_ON1";  /* fn_8004CBB0 */
char lbl_8037D370[] = "MMM_IUSE";           /* fn_8004CE00 */
char lbl_8037D37C[] = "MH_MMIUSE";          /* fn_8004CDF4 */

/* Commands of the unit */
char lbl_8037D388[] = "MMM_DEMAND";         /* fn_8004D560 */
char lbl_8037D394[] = "MH_DEMAND";          /* fn_8004D554 */
char lbl_8037D3A0[12] = "\x97\x76\x90\xBF\x89\x42\x82\xB7"; /* fn_8004D35C: hide "demand" */
char lbl_8037D3AC[] = "MMM_ORDER";          /* fn_8004D7FC */
char lbl_8037D3B8[] = "MH_ORDER";           /* fn_8004D7F0 */
char lbl_8037D3C4[12] = "\x96\xBD\x97\xDF\x89\x42\x82\xB7"; /* fn_8004D5FC: hide "order" */
char lbl_8037D3D0[] = "MMM_FLUTTER";        /* fn_8004D97C */
char lbl_8037D3DC[] = "MMM_DEMETAMOR";      /* fn_8004DA68 */
char lbl_8037D3EC[] = "MH_DEMETAMOR";       /* fn_8004DA5C */
char lbl_8037D3FC[] = "MMM_HMETAMOR";       /* fn_8004DB74 */
char lbl_8037D40C[] = "MH_HMETAMOR";        /* fn_8004DB68 */
char lbl_8037D418[] = "MMM_METAMOR";        /* fn_8004DCA4 */
char lbl_8037D424[] = "MH_METAMOR";         /* fn_8004DC98 */
char lbl_8037D430[] = "MMM_HEALHAND";       /* fn_8004DD6C */
char lbl_8037D440[] = "MH_HEALHAND";        /* fn_8004DD60 */
char lbl_8037D44C[] = "MW_SNARL";           /* fn_8004DD78 */
char lbl_8037D458[] = "IID_LIVE";           /* fn_8004DE70: SID_BLESSING has the range of this staff */
char lbl_8037D464[12] = "\x8F\x6A\x95\x9F\x89\x42\x82\xB7"; /* fn_8004DE70: hide "blessing" */
char lbl_8037D470[] = "IID_REST";           /* fn_8004E0A0: SID_BOON has the range of this staff */
char lbl_8037D47C[12] = "\x8F\x6A\x95\x9F\x89\x42\x82\xB7"; /* fn_8004E0A0: hide "blessing" */
char lbl_8037D488[] = "MMM_ITRADE";         /* fn_8004C814 */
char lbl_8037D494[] = "MH_MMITRADE";        /* fn_8004C808 */
char lbl_8037D4A0[12] = "\x8C\xF0\x8A\xB7\x89\x42\x82\xB7"; /* fn_8004E2A0: hide "trade" */
char lbl_8037D4AC[] = "MMM_ZOEN";           /* fn_8004E508 */
char lbl_8037D4B8[] = "MMM_STEAL";          /* fn_8004E730 */
char lbl_8037D4C4[] = "MH_MMSTEAL";         /* fn_8004E724 */
char lbl_8037D4D0[12] = "\x93\x90\x82\xDE\x89\x42\x82\xB7"; /* fn_8004E544: hide "steal" */
char lbl_8037D4DC[] = "MMM_GALDR";          /* fn_8004E790 */
char lbl_8037D4E8[] = "MH_MMGALDR";         /* fn_8004E94C */
char lbl_8037D4F4[12] = "\x89\xCC\x82\xA4\x89\x42\x82\xB7"; /* fn_8004E79C: hide "sing" */
char lbl_8037D500[] = "MMM_CRECV";          /* fn_8004EB7C */
char lbl_8037D50C[12] = "\x88\xF8\x8C\x70\x82\xAC\x89\x42\x82\xB7"; /* fn_8004E988: hide "take over" */
char lbl_8037D518[] = "MMM_CSEND";          /* fn_8004EDC0 */
char lbl_8037D524[12] = "\x88\xF8\x8C\x70\x82\xAC\x89\x42\x82\xB7"; /* fn_8004EBC0: hide "take over" */
char lbl_8037D530[] = "MH_MMROD";           /* fn_8004EFF8 */
char lbl_8037D53C[] = "MID_Dropoff";        /* fn_8004F258 */
char lbl_8037D548[] = "MMM_DROPOFF";        /* fn_8004F244 */
char lbl_8037D554[] = "MH_MMGOF";           /* fn_8004F238 */
char lbl_8037D560[12] = "\x8D\x7E\x82\xEB\x82\xB7\x89\x42\x82\xB7"; /* fn_8004F04C: hide "put down" */
char lbl_8037D56C[] = "MID_Rescue";         /* fn_8004F51C */
char lbl_8037D578[] = "MMM_RESCUE";         /* fn_8004F4C0: the ids without and with SID_SAVIOR, the same */
char lbl_8037D584[] = "MMM_RESCUE";
char lbl_8037D590[] = "MH_MMRESC";          /* fn_8004F46C: without and with SID_SAVIOR, the same */
char lbl_8037D59C[] = "MH_MMRESC";
char lbl_8037D5A8[12] = "\x8B\x7E\x8F\x6F\x89\x42\x82\xB7"; /* fn_8004F294: hide "rescue" */
char lbl_8037D5B4[] = "MID_Catch";          /* fn_8004F770 */
char lbl_8037D5C0[] = "MMM_CATCH";          /* fn_8004F75C */
char lbl_8037D5CC[] = "MH_MMCATCH";         /* fn_8004F750 */
char lbl_8037D5D8[16] = "\x95\xDF\x82\xE7\x82\xA6\x82\xE9\x89\x42\x82\xB7"; /* fn_8004F558: hide "catch" */
char lbl_8037D5E8[] = "MID_Tackle2";        /* fn_8004F9AC */
char lbl_8037D5F4[] = "MMM_TACKLE2";        /* fn_8004F998 */
char lbl_8037D600[16] = "\x91\xCC\x93\x96\x82\xBD\x82\xE8\x89\x42\x82\xB7"; /* fn_8004F7AC: hide "tackle" */
char lbl_8037D610[] = "MID_Tackle";         /* fn_8004FBE0 */
char lbl_8037D61C[] = "MMM_TACKLE1";        /* fn_8004FBD4 */
char lbl_8037D628[16] = "\x91\xCC\x93\x96\x82\xBD\x82\xE8\x89\x42\x82\xB7"; /* fn_8004F9E8: hide "tackle" */
char lbl_8037D638[] = "MW_SHOOT";           /* fn_8004FD00: the command MMM_SH */
char lbl_8037D644[] = "MMM_EVILEYE";        /* fn_8004FFEC */
char lbl_8037D650[] = "MH_MMEVILEYE";       /* fn_8004FFE0 */
char lbl_8037D660[] = "MMM_WARMUP";         /* fn_800504A0 */
char lbl_8037D66C[] = "MH_MMWARMUP";        /* fn_80050494 */
char lbl_8037D678[] = "MMM_FAIRNESS";       /* fn_80050738 */
char lbl_8037D688[] = "MH_MMFAIR";          /* fn_8005072C */
char lbl_8037D694[] = "MMM_GAMBLE";         /* fn_800509D0 */
char lbl_8037D6A0[] = "MH_MMGAM";           /* fn_800509C4 */
char lbl_8037D6AC[] = "MMM_FRAGT";          /* fn_80050B4C: attack an object, by its kind; this one is the default */
char lbl_8037D6B8[] = "MMM_FRAGS";          /* kind 0x71 */
char lbl_8037D6C4[] = "MMM_FRAGD";          /* kind 0xB6 */
char lbl_8037D6D0[] = "MMM_FRAGW";          /* kind 0xB1 */
char lbl_8037D6DC[] = "MH_FRAGT";           /* fn_80050AF4, the same */
char lbl_8037D6E8[] = "MH_FRAGS";
char lbl_8037D6F4[] = "MH_FRAGD";
char lbl_8037D700[] = "MH_FRAGW";
char lbl_8037D70C[] = "MMM_ATTACK";         /* fn_80050BE0 */
char lbl_8037D718[] = "MH_MMATK";           /* fn_80050BD4 */
char lbl_8037D724[12] = "\x8D\x55\x8C\x82\x89\x42\x82\xB7"; /* fn_80050248: hide "attack". Its body is also inline in
                                                             * fn_8004FFF8, fn_800504AC and fn_80050744 (MMM_WARMUP,
                                                             * MMM_FAIRNESS, MMM_GAMBLE) */
char lbl_8037D730[] = "MMM_ITEM";           /* fn_80050DD8 */
char lbl_8037D73C[12] = "\x8E\x9D\x82\xBF\x95\xA8\x89\x42\x82\xB7"; /* fn_80050C1C: hide "belongings" */
char lbl_8037D748[] = "MMM_GREET";          /* fn_80050F48 */
char lbl_8037D754[] = "MH_MMGREET";         /* fn_80050F3C */
char lbl_8037D760[] = "MW_GREET";           /* fn_80050DE4 */
char lbl_8037D76C[] = "MMM_TALK";           /* fn_800510A0 */
char lbl_8037D778[] = "MH_MMTALK";          /* fn_80051094 */
char lbl_8037D784[] = "MMM_EXTINCTION";     /* fn_80051174 */
char lbl_8037D798[] = "MH_MMEXTINCTION";    /* fn_80051168 */
char lbl_8037D7A8[] = "MMM_TORCH";          /* fn_800512CC */
char lbl_8037D7B4[] = "MH_MMTORCH";         /* fn_800512C0 */
char lbl_8037D7C0[] = "MMM_DOOR";           /* fn_80051568 */
char lbl_8037D7CC[] = "MMM_TBOX";           /* fn_8005157C: a treasure box */
char lbl_8037D7D8[] = "MMM_VISIT";          /* fn_8005178C */
char lbl_8037D7E4[] = "MH_MMVISIT";         /* fn_80051780 */
char lbl_8037D7F0[12] = "\x96\x4B\x96\xE2\x89\x42\x82\xB7"; /* fn_800515B8: hide "visit" */
char lbl_8037D7FC[] = "MH_MMESC";           /* fn_800519B0 */
char lbl_8037D808[12] = "\x97\xA3\x92\x45\x89\x42\x82\xB7"; /* fn_800517E8: hide "escape" */
char lbl_8037D814[] = "MH_MMARR";           /* fn_80051BDC */
char lbl_8037D820[12] = "\x93\x9E\x92\x42\x89\x42\x82\xB7"; /* fn_80051A14: hide "arrive" */
char lbl_8037D82C[] = "MMM_CONQ";           /* fn_80051E30 */
char lbl_8037D838[] = "MH_MMCONQ";          /* fn_80051E24 */
char lbl_8037D844[12] = "\x90\xA7\x88\xB3\x89\x42\x82\xB7"; /* fn_80051C40: hide "conquer" */
char lbl_8037D850[] = "MMM_TAIKI";          /* fn_80051E78: wait */
char lbl_8037D85C[] = "MH_MMTAIKI";         /* fn_80051E6C */

/* Sounds of the menus with a question: open and close (the selection sound is the first string of lbl_8037D8A0) */
char lbl_8037D868[] = "SFX_SYS_ATT_WINDOW_OPEN1";  /* fn_80051EE8 */
char lbl_8037D884[] = "SFX_SYS_ATT_WINDOW_CLOSE1"; /* fn_80051EDC */

#endif

#endif
