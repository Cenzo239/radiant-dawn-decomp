/* The file menu's save-file buffers: lbl_8041CA08/lbl_8041DA88 (two 0x1070-byte save objects built on
   first use, guards lbl_804CB938/lbl_804CB939) and their destructor chain entries lbl_8041C9F8/
   lbl_8041DA78. They are the .bss of the original TU: defined once here so the merged TU has one
   copy, which MWCC then addresses through one base register (fn_801959A0, fn_80196E14, fn_801972FC
   and fn_80198CC0 use the section base, the code before them the names). s_c1..s_b2 are the
   names those four files use. */
#ifndef FM_BSS_H
#define FM_BSS_H
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern "C" { extern u8 lbl_8041C9F8[0x10]; extern u8 lbl_8041CA08[0x1070]; extern u8 lbl_8041DA78[0x10]; extern u8 lbl_8041DA88[0x1098]; }
#else
extern "C" { u8 lbl_8041C9F8[0x10]; u8 lbl_8041CA08[0x1070]; u8 lbl_8041DA78[0x10]; u8 lbl_8041DA88[0x1098]; }
#endif
#define s_c1 lbl_8041C9F8
#define s_b1 lbl_8041CA08
#define s_c2 lbl_8041DA78
#define s_b2 lbl_8041DA88
#endif
