/* Map camera view bounds from the four screen corners, 8012F070. */
#include "game/rH_80112B48/mapcam.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC
extern FE10_PROTO void fn_80011C60(p32arg, void*, Vec*);
#else
extern void fn_80011C60(int, void*, Vec*);
#endif
void fn_8012F070(MapCam* c) {
    f32* q;
    int i;
    ScreenCorners t = lbl_80369260;
    Vec o;
    Vec a;
    Vec b;
    a.x = 1000.0f;
    a.y = 1000.0f;
    b.x = -1000.0f;
    b.y = -1000.0f;
    q = t.v[0];
    for (i = 0; i < 4; i++) {
        fn_80011C60(0, q, &o);
        if (a.x > o.x) a.x = o.x;
        if (a.y > o.y) a.y = o.y;
        if (b.x < o.x) b.x = o.x;
        if (b.y < o.y) b.y = o.y;
        q += 3;
    }
    {
    Vec p = a;
    Vec r = b;
    c->mn = p;
    c->mx = r;
    }
}
}
