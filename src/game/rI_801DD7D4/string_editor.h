#ifndef RI_STRING_EDITOR_H
#define RI_STRING_EDITOR_H

/* The strings of the on-screen string editor's code (0x8022C384-0x8022DFD8), which the compiler pools into one object
 * (lbl_80372034, 0x6C bytes). Every file of the unit that uses one includes this header. */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. The last two are the messages of MSL's
 * basic_string::replace (fn_800250B0, which fn_8022DE0C calls): the original file had them from the inline functions of
 * the string class, whose code the link dropped. */
extern "C" void StringEditorStrPool(const char** p) {
    p[0] = "#E%s";                       /* 0x00 */
    p[1] = "SFX_SYS_SELECT1";            /* 0x05 */
    p[2] = "SFX_SYS_MISS1";              /* 0x15 */
    p[3] = "SFX_SYS_CANCEL1";            /* 0x23 */
    p[4] = "basic_string: out_of_range"; /* 0x33 */
    p[5] = "basic_string: length_error"; /* 0x4E */
}
#endif

#endif
