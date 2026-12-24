/* fn_8023550C: DEMOBeforeRender of the Revolution DEMO library. Remembers the frame's retrace
 * count, sets the viewport of the current render mode (jittered when it renders fields) and
 * invalidates the GP's vertex and texture caches. */
#include "game/auto/m2c_prelude.h"

/* GXRenderModeObj */
typedef struct RMode {
    u32 viTVmode;
    u16 fbWidth, efbHeight, xfbHeight, viXOrigin, viYOrigin, viWidth, viHeight;
    u32 xFBmode;
    u8 field_rendering, aa;
    u8 sample_pattern[12][2];
    u8 vfilter[7];
} RMode;

void fn_80303624(void);                              /* GXInvalidateVtxCache */
void fn_803061BC(void);                              /* GXInvalidateTexAll */
void fn_80308054(f32, f32, f32, f32, f32, f32, u32); /* GXSetViewportJitter */
void fn_80308090(f32, f32, f32, f32, f32, f32);      /* GXSetViewport */
u32 fn_80331194(void);                               /* VIGetRetraceCount */
u32 fn_8033119C(void);                               /* VIGetNextField */
extern u32 lbl_804CB5F0;
extern RMode* lbl_804CBF28;

void fn_8023550C(void) {
    RMode* rmode;

    lbl_804CB5F0 = fn_80331194();
    rmode = lbl_804CBF28;
    if (rmode->field_rendering) {
        fn_80308054(0.0f, 0.0f, rmode->fbWidth, rmode->efbHeight, 0.0f, 1.0f, fn_8033119C());
    } else {
        fn_80308090(0.0f, 0.0f, rmode->fbWidth, rmode->efbHeight, 0.0f, 1.0f);
    }
    fn_80303624();
    fn_803061BC();
}
