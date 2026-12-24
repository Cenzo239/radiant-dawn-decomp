#include "game/auto/m2c_prelude.h"
void DCFlushRange(void *, u32);
void DCInvalidateRange(void *, u32);
s32 OSEnableInterrupts(void);
void OSRestoreInterrupts(s32);
#if TARGET_PC
FE10_PROTO void fn_80237590(short *, short *, unsigned int);
#else
void fn_80237590(s16 *, s16 *, u32);     /* MixAudio */
#endif
void fn_802BCDA4(void *, u32);           /* AIInitDMA */
s32 fn_802BCE44(void);                   /* AIGetDMAStartAddr */
extern u8 lbl_804206C0[2][0x180];        /* SoundBuffer */
extern s32 lbl_804CBF5C;                 /* SoundBufferIndex */
extern void (*lbl_804CBF60)(void);       /* OldAIDMACallback */
extern s16 *lbl_804CBF64;                /* LastAudioBuffer */
extern s16 *lbl_804CBF68;                /* CurAudioBuffer */
extern s32 lbl_804CBF6C;                 /* AudioSystem */

void fn_80237428(void) {
    s32 old;

    if (lbl_804CBF6C == 0) {
        lbl_804CBF5C ^= 1;
        fn_802BCDA4(lbl_804206C0[lbl_804CBF5C], 0x180);
        old = OSEnableInterrupts();
        fn_80237590((s16 *) lbl_804206C0[lbl_804CBF5C], NULL, 0x60);
        DCFlushRange(lbl_804206C0[lbl_804CBF5C], 0x180);
        OSRestoreInterrupts(old);
    } else {
        if (lbl_804CBF6C == 1) {
            if (lbl_804CBF64 != NULL) {
                lbl_804CBF68 = lbl_804CBF64;
            }
            lbl_804CBF60();
            lbl_804CBF64 = (s16 *) (fn_802BCE44() + 0x80000000);
        } else {
            lbl_804CBF60();
            lbl_804CBF68 = (s16 *) (fn_802BCE44() + 0x80000000);
        }
        lbl_804CBF5C ^= 1;
        fn_802BCDA4(lbl_804206C0[lbl_804CBF5C], 0x180);
        old = OSEnableInterrupts();
        if (lbl_804CBF68 != NULL) {
            DCInvalidateRange(lbl_804CBF68, 0x180);
        }
        fn_80237590((s16 *) lbl_804206C0[lbl_804CBF5C], lbl_804CBF68, 0x60);
        DCFlushRange(lbl_804206C0[lbl_804CBF5C], 0x180);
        OSRestoreInterrupts(old);
    }
}
