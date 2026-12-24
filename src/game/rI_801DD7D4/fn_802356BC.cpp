/* fn_802356BC: CreateAudioDecodeThread of the DolphinSDK THPPlayer sample (THPAudioDecode.c).
   The thread, its stack, the two queues and their message arrays are that file's .bss
   (0x8041F090..0x80420418) and are defined here, once: the function reaches all of them through one
   pooled base, and the file's other functions use the thread and the queues by their lbl_ names. */
#include "game/rI_801DD7D4/fn_thp.h"
#pragma auto_inline off

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8041F090[], lbl_804203A8[], lbl_804203C8[];
static u8 AudioDecodeThreadStack[0x1000];
#else
u8 lbl_8041F090[0x318];                   /* AudioDecodeThread */
static u8 AudioDecodeThreadStack[0x1000]; /* lbl_8041F090 + 0x318 */
u8 lbl_804203A8[0x20];                    /* FreeAudioBufferQueue */
u8 lbl_804203C8[0x20];                    /* DecodedAudioBufferQueue */
#endif
static u32 FreeAudioBufferMessage[6];     /* lbl_804203C8 + 0x20 */
static u32 DecodedAudioBufferMessage[6];  /* lbl_804203C8 + 0x38 */
extern int lbl_804CBF48;                  /* AudioDecodeThreadCreated */
void fn_802357E4(void*);                  /* AudioDecoder */
void fn_8023580C(void*);                  /* AudioDecoderForOnMemory */
int fn_802356BC(int prio, void* mem) {
    if (mem != NULL) {
        if (fn_8031FC48(lbl_8041F090, fn_8023580C, mem, AudioDecodeThreadStack + 0x1000, 0x1000, prio, 1) == 0) {
            return 0;
        }
    } else {
        if (fn_8031FC48(lbl_8041F090, fn_802357E4, 0, AudioDecodeThreadStack + 0x1000, 0x1000, prio, 1) == 0) {
            return 0;
        }
    }
    fn_8031D224(lbl_804203A8, FreeAudioBufferMessage, 6);
    fn_8031D224(lbl_804203C8, DecodedAudioBufferMessage, 6);
    lbl_804CBF48 = 1;
    return 1;
}
}
