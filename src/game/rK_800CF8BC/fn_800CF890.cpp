/* The two icon sheets of "window/icon.cms": the objects, their static initialiser (fn_800CF890) and the methods of their
 * classes (spritesheet.h). The compiler makes the two vtables here, lbl_803839D0 of IconSheet32 and lbl_80383A24 of
 * IconSheet24. That of the base class is not in the DOL: the constructors' store of it is dead. */
#include "game/rK_800CF8BC/types.h"
#include "game/rK_800CF8BC/spritesheet.h"

extern "C" {
/* The objects as plain memory: a class object would get a static initialiser of its own next to fn_800CF890. */
struct SheetMem {
    SheetData d;
    const void* vt;
};
#if TARGET_PC /* the port takes the data objects, vtables included, from the dtk split */
extern u8 lbl_80383A24[];
extern u8 lbl_803839D0[];
extern SheetMem lbl_803E7290;
extern SheetMem lbl_803E72D8;

void fn_800CF890() {
    lbl_803E7290.vt = lbl_80383A24;
    lbl_803E72D8.vt = lbl_803839D0;
}
#else
SheetMem lbl_803E7290; /* IconSheet24 */
SheetMem lbl_803E72D8; /* IconSheet32 */

/* __ct is the compiler's own name of a constructor (a placement new tests the address first). */
void fn_800CF890() {
    ((IconSheet24*)&lbl_803E7290)->__ct();
    ((IconSheet32*)&lbl_803E72D8)->__ct();
}
#endif

/* IconSheet24: 32 x 10 cells of 24 x 24 */
int fn_800CF8BC() { return 0; }
int fn_800CF8C4() { return 0x20; }
int fn_800CF8CC() { return fn_801D09F0() ? 18.331657f : 24.0f; }
int fn_800CF90C() { return 0x18; }
int fn_800CF914() { return 0x18; }
int fn_800CF91C() { return fn_801D09F0() ? 18.331657f : 24.0f; }
int fn_800CF95C() { return 0xA; }
int fn_800CF964() { return 0xF0; }
int fn_800CF96C() { return fn_801D09F0() ? 586.61304f : 768.0f; }

/* IconSheet32: 32 x 3 cells of 32 x 32 */
int fn_800CF9AC() { return 0x20; }
int fn_800CF9B4() { return fn_801D09F0() ? 24.442211f : 32.0f; }
int fn_800CF9F4() { return 0x20; }
int fn_800CF9FC() { return fn_801D09F0() ? 24.442211f : 32.0f; }
int fn_800CFA3C() { return 3; }
int fn_800CFA44() { return 0x20; }
int fn_800CFA4C() { return 0x60; }
int fn_800CFA54() { return fn_801D09F0() ? 782.15076f : 1024.0f; }
int fn_800CFA94() { return 1; }

const char* fn_800CFA9C(IconSheet32* s) { return s->iconFile(); }
const char* fn_800CFAD4(IconSheet24* s) { return s->iconFile(); }
}
