#ifndef RK_800CF8BC_MUEFFECT_H
#define RK_800CF8BC_MUEFFECT_H

/* Process scripts of the effect models (one original file, 0x800E1DEC-0x800E5DE4). They are defined in fn_800E1E00.cpp,
 * each at its place among the jump tables. A script is a run of command words (opcode in bits 0-11, length in words in
 * bits 12-15, argument in the upper half), some with an operand. Used here:
 *   0x1001 label (argument: its number)            0x2003 name of the process
 *   0x2004 callback at its end                     0x100A wait one frame
 *   0x200F call                                    0x201A call every frame until fn_80083B78
 *   0x2014 wait while the call returns nonzero     0x2015 wait until it returns nonzero
 *   0      end */
extern void* lbl_80384218[]; /* E_MuSoundStack (WaitProc): the sound groups the effects have loaded. It ends when no
                              * effect has used them for 0x708 frames, and its end callback releases them. */
extern void* lbl_80384278[]; /* E_MuEffect (ModelProc): an effect model */
extern void* lbl_803842C8[]; /* E_MuShoot (RotProc): child of an effect model, moves it from one point to another */

#endif
