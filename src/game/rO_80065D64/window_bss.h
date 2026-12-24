/* The variables of the translation unit of the window drawing (0x8006DECC..0x80075874), defined once so that a merged
   source has one copy, in address order: .sbss 0x804CB580-0x804CB598.
   The first four are the picture files of the windows: fn_8006DF48 loads them, fn_8006DFC4 frees them, and
   fn_80006A64(file, &tex, i) makes a texture object of picture i. Other units draw with three of them too. */
#ifndef RO_WINDOW_BSS_H
#define RO_WINDOW_BSS_H

#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_804CB580;
extern void* lbl_804CB584;
extern void* lbl_804CB588;
extern void* lbl_804CB58C;
extern int lbl_804CB590;
#else
void* lbl_804CB580; /* window/route.tpl: the path of a unit on the map */
void* lbl_804CB584; /* window/tut.tpl: loaded and freed, but nothing draws with it */
void* lbl_804CB588; /* window/xinfo/xinfo.cms: digits, icons and panels of the functions at 0x801BC88C */
void* lbl_804CB58C; /* window/always/always.cms: frames, name plates and icons that every screen uses */
int lbl_804CB590;   /* frame of the arrows of the weapon triangle, 0 to 23 (fn_800739A4) */
#endif
#ifdef __cplusplus
}
#endif

#endif
