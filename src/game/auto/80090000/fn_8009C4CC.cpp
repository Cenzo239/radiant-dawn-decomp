#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
class V { public: virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual int s5(); virtual int s6(); virtual int s7(); virtual int s8(); virtual int s9(); virtual int s10(); virtual int s11(); virtual int s12(); virtual int s13(); virtual int s14(); virtual int s15(); virtual int s16(); };
extern "C" {
#if TARGET_PC
FE10_PROTO void fn_80083DC4(p32arg, s32);
#else
void fn_80083DC4(s32, s32);
#endif
s8 *fn_8024BCA0();
extern V *lbl_804CB5B8;

#if !TARGET_PC /* the port takes the data objects from the dtk split */
void fn_80044654(void);        /* opens the heaps of the map and loads its common files */
void fn_8009C454(void);
void fn_8009C45C(void);
void fn_8009C460(s32 arg0);
void* fn_8009C464(void* parent);
void fn_8009C474(void);
void fn_80044914(void* proc);
void fn_800F3874(void);
void fn_80044850(void);
void fn_800787E4(void);        /* closes the last heap */
void fn_8009C4CC(s32 arg0);
void fn_8009C52C(s32 arg0);
void fn_8009C574(void* proc);
void fn_8009C5C0(void);

/* Scripts of the end of the game (format: rJ_800799AC/NOTES.md, "Script format"). Commands: 0x2003 name of the proc,
 * 0x2004 called when it ends, 0x2005 called every frame, 0x200F call, 0x201A call every frame until fn_80083B78,
 * 0x1001 label, 0x100A wait n frames, 0x1104 wait until no fade runs, 0x2102 screen fade n in ms, 0x110F wait for
 * the functions that run after drawing, 0 end; the upper half of the word is n. */
#pragma pool_strings off
#pragma readonly_strings on
/* The epilogue on the map (fn_8009C460), then the event GrandFinale (fn_8009C464); no dimming of the screen between
 * fn_8009C454 and fn_8009C474. Started by fn_8009C4BC. */
void* lbl_80381960[30] = {
    (void*)0x2003, (void*)"Finale",
    (void*)0x54911001,
    (void*)0x200F, (void*)fn_80044654,
    (void*)0x200F, (void*)fn_8009C454,
    (void*)0x200F, (void*)fn_8009C45C,
    (void*)0x200F, (void*)fn_8009C460,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_8009C464,
    (void*)0x200F, (void*)fn_8009C474,
    (void*)0x200F, (void*)fn_80044914,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800F3874,
    (void*)0x200F, (void*)fn_80044850,
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x200F, (void*)fn_800787E4,
    (void*)0x200F, (void*)fn_800787E4,
    0,
};
/* FinEffect: starts the effect EID_FIN (fn_8009C52C), waits 3030 frames and then for a button (fn_8009C574), and fades
 * to black in a second. fn_8009C4CC can jump to the fade (label 0x63) before that. Started by fn_8009C62C. */
void* lbl_803819D8[16] = {
    (void*)0x2003, (void*)"P_FIN",
    (void*)0x2004, (void*)fn_8009C5C0,
    (void*)0x2005, (void*)fn_8009C4CC,
    (void*)0x200F, (void*)fn_8009C52C,
    (void*)0xBD6100A,
    (void*)0x201A, (void*)fn_8009C574,
    (void*)0x631001,
    (void*)0x32102, (void*)1000,
    (void*)0x1104,
    0,
};
#endif

void fn_8009C4CC(s32 arg0) {
    if (((u8) M2C_FIELD(fn_8024BCA0(), u8 *, 0x34) > 1U) && (lbl_804CB5B8->s16() & 0x4000)) {
        fn_80083DC4(arg0, 0x63);
    }
}
}
