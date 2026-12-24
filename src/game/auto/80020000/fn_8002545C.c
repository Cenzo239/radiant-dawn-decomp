#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * fn_80060728(void *);
#else
s8 * fn_80060728();
#endif
M2C_UNK fn_80193054();
s32 fn_80245DFC(s8 *);
#if TARGET_PC
FE10_PROTO void fn_8024BA84(unsigned char, void *);
#else
M2C_UNK fn_8024BA84();
#endif
s8 * fn_8024BCA0();
#if TARGET_PC
FE10_PROTO void fn_8028392C(const void *, int, int, unsigned char, void *, int);
#else
M2C_UNK fn_8028392C();
#endif
extern u8 lbl_803CAB38[0x988];

/* Strings of the original file (0x80025388-0x80025A74): ids of messages (FM_), names of processes (E_) and a script flag.
   The compiler pools them into one read-only object, in the order of their first use, and the functions reach each one by
   its offset. _N: where the battle goes on after the save, see fn_80025830. */
#if TARGET_PC
extern const char lbl_80361260[];
#else
const char lbl_80361260[] =
    "FM_INTR_SAVING\0"       /* 0x00 saving */
    "FM_INTR_SAVING_N\0"     /* 0x0F */
    "FM_ERR_INTR\0"          /* 0x20 */
    "FM_IB\0"                /* 0x2C hint below an error */
    "FM_ERR_ECC_CRIT_INTR\0" /* 0x32 */
    "FM_ERR_CORRUPT\0"       /* 0x47 */
    "FM_INTR_DONE\0"         /* 0x56 saved */
    "FM_INTR_DONE_N\0"       /* 0x63 */
    "FM_IE\0"                /* 0x72 hint below it */
    "E_BMapBGMCtrl\0"        /* 0x78 */
    "E_BMapPlph\0"           /* 0x86 process of the player phase */
    "\x83\x78\x81\x5B\x83\x58\x83\x81\x83\x6A\x83\x85\x81\x5B\x89\x42\x82\xB7"; /* 0x91 "hide the base menu" */
#endif

void fn_8002545C(s32 arg0) {
    s8 *temp_r31;

    temp_r31 = fn_8024BCA0();
    if (fn_80245DFC(temp_r31) != 0) {
        fn_8024BA84(M2C_FIELD(temp_r31, u8 *, 0x30), arg0);
    }
    fn_80193054();
    if ((u8) M2C_FIELD(fn_80060728(lbl_803CAB38), u8 *, 0x11) == 2) {
        fn_8028392C(lbl_80361260, 0, 0, 0, arg0, 1);
        return;
    }
    fn_8028392C(lbl_80361260 + 0xF, 0, 0, 0, arg0, 1);
}
