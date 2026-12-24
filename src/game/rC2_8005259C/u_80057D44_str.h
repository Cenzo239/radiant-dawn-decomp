#ifndef RC2_U_80057D44_STR_H
#define RC2_U_80057D44_STR_H

/* The code strings of 0x800577BC-0x800601E4 (deployment screen), which the compiler pools into one read-only object
 * (lbl_80361F9C, 0x13C bytes). The functions write them as literals, so that the pool belongs to the source like in the
 * original. The strings of the virtual functions of the menus are not in the pool: see fn_8005F4F0.cpp. */
#pragma pool_strings on
#pragma readonly_strings on

/* Name of the event flag of a chapter that starts from an event, without this screen: Shift-JIS "event advance" */
#define STR_EVENT_ADVANCE "\x83\x43\x83\x78\x83\x93\x83\x67\x90\x69\x8C\x82"

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. */
#ifdef __cplusplus
extern "C"
#endif
void SallyStrPool(const char** p)
{
    *p++ = STR_EVENT_ADVANCE;            /* 0x00 */
    *p++ = "E_Event";                    /* 0x0D: name of the event process */
    *p++ = "RID_SALLY_BGMASK";           /* 0x15: the picture behind the menus */
    *p++ = "shop/shopitem_n.bin";        /* 0x26: stock of the shops, by difficulty */
    *p++ = "shop/shopitem_h.bin";        /* 0x3A */
    *p++ = "shop/shopitem_m.bin";        /* 0x4E */
    *p++ = "E_SallyToken";               /* 0x62: name of a process of this file (lbl_8037E108) */
    *p++ = "";                           /* 0x6F: first text of the help bar */
    *p++ = "BGM_SELECT2";                /* 0x70 */
    *p++ = "SFX_SYS_ENEMY_UNIT_SELECT1"; /* 0x7C */
    *p++ = "SFX_SYS_MISS1";              /* 0x97 */
    *p++ = "SFX_SYS_UNIT_SELECT1";       /* 0xA5 */
    *p++ = "SFX_SYS_ENEMY_UNIT_CANCEL1"; /* 0xBA */
    *p++ = "SFX_SYS_CANCEL1";            /* 0xD5 */
    *p++ = "SFX_SYS_SELECT1";            /* 0xE5 */
    *p++ = "SFX_SYS_UNIT_CHANGE1";       /* 0xF5 */
    *p++ = "WSHOP_ITEMS_%s";             /* 0x10A: item lists of the shops of a chapter */
    *p++ = "ISHOP_ITEMS_%s";             /* 0x119 */
    *p++ = "MESS_COMMON_HELP00";         /* 0x128 */
}
#endif

#endif
