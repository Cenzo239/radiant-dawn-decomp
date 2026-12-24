/* Tile set of the menu background (unit 8018574C-80185C7C). The class's inline comes before every
   function of the original file: MWCC makes the name table lbl_804CE708 where the inline is defined,
   so it is the first item of the .sdata2 pool, ahead of fn_8018574C's literals. */
#ifndef U_8018574C_H
#define U_8018574C_H
extern "C" {
extern void fn_800068A0(void*, const char*);
#pragma push
#pragma readonly_strings on /* lbl_8036BC48, lbl_8036BC58 are .rodata */
static inline void BackOpen(void** arch, int mode) {
    const char* names[2] = { "window/back.cms", "window/back2.cms" };
    fn_800068A0(arch, names[mode]);
}
#pragma pop
}
#endif
