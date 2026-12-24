#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* kills the map object processes (all but E_BuildFade) */
extern void fn_800846BC(void*);

/* Scripts of the map object processes: a 0x20xx word is followed by a pointer (name or function), 0 ends the script.
 * Created by fn_801CAA24 (E_BuildAnim), fn_801CAD54 (E_BuildRotate), fn_801CB0A4 (E_BuildColor), fn_801CB2CC and
 * fn_801CB3B4 (E_BuildFade), fn_801CB5EC (E_BuildBright) and fn_801CB920 (E_BuildFlash). The original TU defines them:
 * fn_801CBA0C reaches them all from one base register. */
extern void* lbl_8038ACF8[];
extern void* lbl_8038AD38[];
extern void* lbl_8038AD60[];
extern void* lbl_8038AD88[];
extern void* lbl_8038ADA8[];
extern void* lbl_8038ADD0[];
#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern char lbl_8036E930[]; /* "E_BuildAnim" */
extern char lbl_8036E93C[]; /* "E_BuildRotate" */
extern char lbl_8036E94C[]; /* "E_BuildColor" */
extern char lbl_8036E95C[]; /* "E_BuildFade" */
extern char lbl_8036E968[]; /* "E_BuildBright" */
extern char lbl_8036E978[]; /* "E_BuildFlash" */
extern void fn_801CA688(void*);
extern void fn_801CA858(void*);
extern void fn_801CA920(void*);
extern void fn_801CA9C4(void*);
extern void fn_801CABAC(void*);
extern void fn_801CAC38(void*);
extern void fn_801CAC64(void*);
extern void fn_801CADE0(void*);
extern void fn_801CAE28(void*);
extern void fn_801CAE88(void*);
extern void fn_801CB190(void*);
extern void fn_801CB1A0(void*);
extern void fn_801CB4A0(void*);
extern void fn_801CB4B8(void*);
extern void fn_801CB504(void*);
extern void fn_801CB6A4(void*);
extern void fn_801CB6D4(void*);
extern void fn_801CB734(void*);
void* lbl_8038ACF8[16] = {
    (void*)0x2003, lbl_8036E930, (void*)0x100A, (void*)0x1001, (void*)0x200F, (void*)fn_801CA688,
    (void*)0x2004, (void*)fn_801CA9C4, (void*)0x201A, (void*)fn_801CA858, (void*)0x63100C, (void*)0xA1001,
    (void*)0x201A, (void*)fn_801CA920, (void*)0x631001, 0,
};
void* lbl_8038AD38[10] = {
    (void*)0x2003, lbl_8036E93C, (void*)0x100A, (void*)0x2004, (void*)fn_801CAC38,
    (void*)0x200F, (void*)fn_801CABAC, (void*)0x201A, (void*)fn_801CAC64, 0,
};
void* lbl_8038AD60[10] = {
    (void*)0x2003, lbl_8036E94C, (void*)0x100A, (void*)0x2004, (void*)fn_801CAE28,
    (void*)0x200F, (void*)fn_801CADE0, (void*)0x201A, (void*)fn_801CAE88, 0,
};
void* lbl_8038AD88[8] = {
    (void*)0x2003, lbl_8036E95C, (void*)0x100A, (void*)0x2004, (void*)fn_801CB190,
    (void*)0x201A, (void*)fn_801CB1A0, 0,
};
void* lbl_8038ADA8[10] = {
    (void*)0x2003, lbl_8036E968, (void*)0x100A, (void*)0x2004, (void*)fn_801CB4B8,
    (void*)0x200F, (void*)fn_801CB4A0, (void*)0x201A, (void*)fn_801CB504, 0,
};
void* lbl_8038ADD0[10] = {
    (void*)0x2003, lbl_8036E978, (void*)0x100A, (void*)0x2004, (void*)fn_801CB6D4,
    (void*)0x200F, (void*)fn_801CB6A4, (void*)0x201A, (void*)fn_801CB734, 0,
};
#endif

void fn_801CBA0C(void) {
    fn_800846BC(lbl_8038AD60);
    fn_800846BC(lbl_8038ADA8);
    fn_800846BC(lbl_8038ADD0);
    fn_800846BC(lbl_8038AD38);
    fn_800846BC(lbl_8038ACF8);
}
}
