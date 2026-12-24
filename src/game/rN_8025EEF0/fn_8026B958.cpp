/* Title intro: the process script of the character intros and the function that starts it. */
#include "game/rN_8025EEF0/types.h"

#pragma use_lmw_stmw on

extern "C" {

void* fn_80081194(void* script, void* parent); /* Proc_CreateBlocking */

#if TARGET_PC
extern u8 lbl_80391E80[]; /* the port takes the data objects from the dtk split */
#else
void fn_8026A9D4(void* p);
void fn_8026AB04(void* p);
void fn_8026AB7C(void* p);
void fn_8026AC20(void* p);
void fn_8026AC84(void* p);
void fn_8026AD20(void* p);
void fn_8026AD38(void* p);
void fn_8026AE04(void* p);
void fn_8026AEA0(void* p);
void fn_8026AEB8(void* p);
void fn_8026AF24(void* p);
void fn_8026B0E8(void* p);
void fn_8026B1A4(void* p);
void fn_8026B200(void* p);
void fn_800E4548(void* p);

/* Class of the intro process. Commands: the opcode in the low 12 bits (0x003 name, 0x005 idle function, 0x00A yield,
   0x00C go to label, 0x00F call, 0x01A loop function, 0x028 sleep in ms, 0x001 label; 0x102 fade and 0x104 wait for
   it, 0x10F wait until the callbacks queued for the end of drawing have run), the length in words in bits 12-15, the
   argument in the high half. */
// Original address: 0x80391E80.
#pragma push
#pragma pool_strings off /* the name stands alone in front of the unit's string pool (0x80373070) */
#pragma readonly_strings on
void* lbl_80391E80[72] = {
    (void*)0x2003, (void*)"E_IntroProc", (void*)0x100A,
    (void*)0x200F, (void*)fn_8026A9D4,
    /* the "unit profile" effect in front of the characters; any button skips to label 4 */
    (void*)0x22102, 0, (void*)0x200F, (void*)fn_8026AC20, (void*)0x201A, (void*)fn_8026AC84, (void*)0x32102, 0,
    (void*)0x200F, (void*)fn_800E4548, (void*)0x200F, (void*)fn_8026AD20, (void*)0x100A, (void*)0x110F,
    /* label 0: the effect with the current character */
    (void*)0x1001, (void*)0x1114, (void*)0x22102, 0,
    (void*)0x200F, (void*)fn_8026AD38, (void*)0x100A, (void*)0x200F, (void*)fn_8026AEB8,
    (void*)0x201A, (void*)fn_8026AE04, (void*)0x32102, 0,
    (void*)0x200F, (void*)fn_800E4548, (void*)0x200F, (void*)fn_8026AEA0, (void*)0x100A, (void*)0x110F,
    /* label 1: the character's profile screen */
    (void*)0x11001, (void*)0x200F, (void*)fn_8026AF24, (void*)0x2005, (void*)fn_8026B200,
    (void*)0x22102, (void*)0x10A, (void*)0x1104, (void*)0x201A, (void*)fn_8026B0E8,
    (void*)0x32102, (void*)0x1F4, (void*)0x1104, (void*)0x200F, (void*)fn_800E4548, (void*)0x2005, 0,
    /* label 2: free the scene */
    (void*)0x21001, (void*)0x200F, (void*)fn_8026B1A4, (void*)0x100A, (void*)0x110F, (void*)0x3100C,
    /* label 3: the next character of the group and back to label 0; behind the last one, label 4 */
    (void*)0x31001, (void*)0x200F, (void*)fn_8026AB7C, (void*)0x100C,
    /* label 4: the end */
    (void*)0x41001, (void*)0x200F, (void*)fn_8026AB04, (void*)0x100A, (void*)0x110F, (void*)0x7D01028,
    0,
};
#pragma pop
#endif

void* fn_8026B958(void* parent) { return fn_80081194(lbl_80391E80, parent); }

}
