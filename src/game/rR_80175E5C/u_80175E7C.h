/* Shared by the files of link unit 0x80175E7C-0x8017F138 (C and C++).
 *
 * The string pool of the original TU, .rodata lbl_8036B4C8 (0x150 bytes). It also holds the strings of functions the
 * link dropped (the names of the screen filters, the std container errors), so a pool made by the code that is left
 * would not have these offsets. The pool stays in the dtk split and the code reaches each string from its base, which
 * is what the original instructions do (lis/addi base, addi offset). */
#ifndef RR_U_80175E7C_H
#define RR_U_80175E7C_H

#ifdef __cplusplus
extern "C" {
#endif
extern const char lbl_8036B4C8[];
#ifdef __cplusplus
}
#endif

#define STR_SCROLLBAR (lbl_8036B4C8 + 0x00) /* "window/scrollbar.cms" */
#define STR_EMPTY     (lbl_8036B4C8 + 0x15) /* "" */
#define STR_NAME_NUM  (lbl_8036B4C8 + 0x2A) /* "%s%d" */
#define STR_ARROW1    (lbl_8036B4C8 + 0x2F) /* "EID_ARROW1" */
#define STR_ARROW3    (lbl_8036B4C8 + 0x3A) /* "EID_ARROW3" */
#define STR_WAVE      (lbl_8036B4C8 + 0xC3) /* "wave" */
#define STR_WAVEB     (lbl_8036B4C8 + 0xC8) /* "waveB" */
#define STR_FRAMES    (lbl_8036B4C8 + 0xCE) /* "%3d/%3d" */

#endif
