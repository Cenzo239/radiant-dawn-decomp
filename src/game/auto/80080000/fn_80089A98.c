#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fn_80089388(int, void **);
extern u8 lbl_80381058[0x58];
#else
M2C_UNK fn_80089388();

s32 fn_800894B0(s8 *);
s32 fn_80089504(s8 *);
s32 fn_80089558(s8 *);
s32 fn_8008956C(s8 *);
s32 fn_800895D0(s8 *);
s32 fn_8008961C(s8 *);
s32 fn_80089668(s8 *);
s32 fn_800896BC(s8 *);
s32 fn_800896F8(s8 *);
s32 fn_80089744(s8 *);
s32 fn_800897AC(s8 *);
s32 fn_80089814(s8 *);
s32 fn_8008987C(s8 *);
s32 fn_800898B4(s8 *);
s32 fn_800898EC(s8 *);
s32 fn_80089924(s8 *);
s32 fn_80089970(s8 *);
s32 fn_800899BC(s8 *);
s32 fn_800899E8(s8 *);
s32 fn_80089A34(s8 *);
s32 fn_80089A58(s8 *);

/* A command of the process scripts: takes the process, returns 0 to leave the script until the next frame */
typedef s32 (*ProcCmd)(s8 *);

/* Table 1 of the script commands, those that need other parts of the game (table 0 and the format of the command word:
 * game/rJ_800799AC/fn_80081050.cpp). n is the upper half of the word, its operands follow it. */
ProcCmd lbl_80381058[21] = {
    fn_800894B0, /* 0x3100 f arg: call f(arg) in this frame when layer n is drawn */
    fn_80089558, /* 0x2101 nothing, skips one operand */
    fn_8008956C, /* 0x2102 ms: start the screen fade n; fade 7 also waits for the next frame */
    fn_800895D0, /* 0x2103 ms: start the screen fade n */
    fn_8008961C, /* 0x1104 wait for the end of the screen fade */
    fn_80089668, /* 0x3105 name size: open a heap; size -1 is all that is free */
    fn_800896BC, /* 0x1106 close the last heap */
    fn_80089504, /* 0x2107 f: call f(process) in this frame when layer n is drawn */
    fn_800896F8, /* 0x1108 wait for the end of the fade that covers everything */
    fn_80089744, /* 0x2109 id: goto label n if the event script exists */
    fn_800897AC, /* 0x210A id: goto label n if it does not exist */
    fn_80089814, /* 0x210B id: run the event script and wait for its end */
    fn_8008987C, /* 0x210C f: child process that calls f every frame */
    fn_800898B4, /* 0x210D name: start mark of a timing */
    fn_800898EC, /* 0x210E name: end mark of a timing */
    fn_80089924, /* 0x110F wait until the callbacks that run after drawing are done */
    fn_80089970, /* 0x1110 wait until the files being read are complete */
    fn_800899BC, /* 0x1111 store n, the phase of the game, in lbl_803CAB38 + 0x9C */
    fn_800899E8, /* 0x1112 wait for the sound manager */
    fn_80089A34, /* 0x1113 end this process */
    fn_80089A58, /* 0x1114 free the loaded files that nobody uses */
};
#endif

/* Registers the table */
void fn_80089A98(void) {
    fn_80089388(1, lbl_80381058);
}
