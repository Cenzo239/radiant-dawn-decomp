/* The process E_TimeScale: its script and its functions. fn_800AA848 itself is in fn_800AA548.cpp, with the rest of the
 * battle map actor. */
#include "game/rG_800A3D88/types.h"

extern "C" {

void fn_80083B78(void*);
void fn_80006D00(void*, f32);

/* Slow motion for some frames; fn_800AD068 starts it when a mastery skill or the last blow hits. */
struct FadeP {
    u8 pad[0x30];
    s32 i;      /* frames so far */
    s32 n;      /* length in frames */
    s32 wait;   /* frames before it starts */
    f32 step;   /* scale of the time, 1.0 = normal speed */
};

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80382220[];
#else
void fn_800AAD38(FadeP*);
void fn_800AAD44(FadeP*);
void fn_800AAD54(FadeP*);
#pragma push
#pragma pool_strings off /* the name of the process is an object of its own */
#pragma readonly_strings on
/* Its script. Command words: rJ_800799AC/NOTES.md, "Script format". */
void* lbl_80382220[11] = {
    (void*)0x2003, (void*)"E_TimeScale",
    (void*)0x1008,                     /* ends the slow motion that still runs */
    (void*)0x100A,                     /* starts in the next frame */
    (void*)0x200F, (void*)fn_800AAD38, /* no frames yet */
    (void*)0x2004, (void*)fn_800AAD44, /* when it ends: normal speed */
    (void*)0x201A, (void*)fn_800AAD54, /* every frame: waits, then sets the scale until the frames are over */
    0,
};
#pragma pop
#endif

void fn_800AAD38(FadeP* p) {
    p->i = 0;
}

void fn_800AAD44(FadeP* p) {
    p->i = 0;
    fn_80006D00(p, 1.0f);
}

void fn_800AAD54(FadeP* p) {
    if (p->wait > 0) {
        p->wait--;
    } else {
        fn_80006D00(p, p->step);
        p->i++;
        if (p->i >= p->n) {
            fn_80083B78(p);
        }
    }
}

} // extern "C"
