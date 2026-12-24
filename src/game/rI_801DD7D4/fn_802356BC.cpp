/* fn_802356BC: CreateAudioDecodeThread, fn_802358B8: AudioDecode of the DolphinSDK THPPlayer sample (THPAudioDecode.c).
   The thread, its stack, the two queues and their message arrays are that file's .bss
   (0x8041F090..0x80420418) and are defined here, once, with its .sbss: fn_802356BC reaches all of them through one
   pooled base, and the file's other functions use the thread and the queues by their lbl_ names. */
#include "game/rI_801DD7D4/fn_thp.h"
#pragma auto_inline off

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8041F090[], lbl_804203A8[], lbl_804203C8[];
static u8 AudioDecodeThreadStack[0x1000];
extern int lbl_804CBF48;
#else
u8 lbl_8041F090[0x318];                   /* AudioDecodeThread */
static u8 AudioDecodeThreadStack[0x1000]; /* lbl_8041F090 + 0x318 */
u8 lbl_804203A8[0x20];                    /* FreeAudioBufferQueue */
u8 lbl_804203C8[0x20];                    /* DecodedAudioBufferQueue */
int lbl_804CBF48;                         /* AudioDecodeThreadCreated */
#endif
static u32 FreeAudioBufferMessage[6];     /* lbl_804203C8 + 0x20 */
static u32 DecodedAudioBufferMessage[6];  /* lbl_804203C8 + 0x38 */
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

struct AudioBuffer { void* buffer; void* curPtr; u32 validSample; }; /* THPAudioBuffer */
struct ReadBuffer { void* ptr; int frameNumber; };                   /* THPReadBuffer */
extern "C" u32 fn_8032D644(void* audio, u32 data, int channel);      /* THPAudioDecode: returns the number of samples */
#define ActivePlayer lbl_80420420

static inline AudioBuffer* PopFreeAudioBuffer(void) {
    AudioBuffer* m;
    fn_8031D34C(lbl_804203A8, &m, 1);
    return m;
}

/* Decodes the sound of a frame, one component among the picture and others, into a free buffer. */
extern "C" void fn_802358B8(ReadBuffer* rb) {
    AudioBuffer* m; u32 i;
    u32* sizes = (u32*)((u8*)rb->ptr + 8);
    u8* ptr = (u8*)rb->ptr + ActivePlayer.a6c * 4 + 8;
    m = PopFreeAudioBuffer();
    for (i = 0; i < ActivePlayer.a6c; i++) {
        switch (ActivePlayer.a70[i]) {
        case 1: {
            AudioBuffer* msg = m;
            msg->validSample = fn_8032D644(msg->buffer, (u32)ptr + *sizes * ActivePlayer.ec, 0);
            msg->curPtr = msg->buffer;
            fn_8031D284(lbl_804203C8, msg, 1);
            return; }
        }
        ptr += *sizes;
        sizes++;
    }
}
