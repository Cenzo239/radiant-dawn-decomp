#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fn_800444F4(int);
FE10_PROTO void fn_80084F0C(char *);
#else
M2C_UNK fn_800444F4();
M2C_UNK fn_80084F0C();
#endif
M2C_UNK fn_800C4348();
#if TARGET_PC
FE10_PROTO void fn_800CD4A4(int);
#else
M2C_UNK fn_800CD4A4();
#endif
M2C_UNK fn_800CDE60();
s8 * fn_8024BCA0();

/* The entries of the menu of the map (class tables in rA_800068A0/fn_80025A74.cpp) have inline virtual functions,
   0x80025B0C-0x80025F88, which are link units of their own here. Their strings are writable and stand together, in the
   order of the classes: .data 0x80379288-0x80379358 and, up to 8 bytes, .sdata 0x804CA070-0x804CA088. MBM_ is the id of the
   text of an entry and MH_ the one of its help; the Shift-JIS strings are the script flags that hide an entry (tested with
   fn_8004A70C). */
#if TARGET_PC
extern u8 lbl_80379288[0xb];
#else
char lbl_80379288[] = "E_BMapPlph";                       /* reset: the process of the player phase, which it ends */
char lbl_80379294[] = "MBM_TEND";                         /* end of the turn */
char lbl_803792A0[] = "MH_BMEND";
char lbl_803792AC[] = "\x8F\x49\x97\xB9\x89\x42\x82\xB7"; /* flag "hide the end of the turn" */
char lbl_803792B8[] = "MH_BMENV";                         /* settings */
char lbl_803792C4[] = "\x8A\xC2\x8B\xAB\x89\x42\x82\xB7"; /* flag "hide the settings" */
char lbl_803792D0[] = "MBM_INTR";                         /* suspend; _N: where the battle goes on after the save */
char lbl_803792DC[] = "MBM_INTR_N";
char lbl_803792E8[] = "MH_BMINTR";
char lbl_803792F4[] = "MH_BMINTR_N";
char lbl_80379300[] = "MW_NOCARD";                        /* shown when the entry is grey */
char lbl_8037930C[] = "\x92\x86\x92\x66\x89\x42\x82\xB7"; /* flag "hide the suspend" */
char lbl_80379318[] = "MH_BMTUT";                         /* guide */
char lbl_80379324[] = "\x8E\x77\x93\xEC\x89\x42\x82\xB7"; /* flag "hide the guide" */
char lbl_80379330[] = "MBM_UNITS";                        /* units */
char lbl_8037933C[] = "MH_BMUNITS";
char lbl_80379348[] = "\x95\x94\x91\xE0\x89\x42\x82\xB7"; /* flag "hide the units" */

char lbl_804CA070[] = "Reset";
char lbl_804CA078[] = "MBM_ENV"; /* settings */
char lbl_804CA080[] = "MBM_TUT"; /* guide */
#endif

s32 fn_80025B0C(void) {
    s8 *temp_r3;

    temp_r3 = fn_8024BCA0();
    M2C_FIELD(temp_r3, s32 *, 0x40) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x40) & 0xFFFFFFC7);
    fn_800CDE60();
    fn_800C4348();
    fn_800CD4A4(5);
    fn_800444F4(6);
    fn_80084F0C(lbl_80379288);
    return 5;
}
