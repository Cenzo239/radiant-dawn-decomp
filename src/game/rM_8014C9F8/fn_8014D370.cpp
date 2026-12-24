/* Snow particles: three flakes per process, 8014D370..8014DC50. */
#include "game/rM_8014C9F8/u_8014D370.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80369C30) */

extern "C" {

extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void fn_8007E374(u8*, p32arg, int);
#else
extern void fn_8007E374(u8*, int, int);
#endif
extern void fn_8007E7DC(u8);
extern void fn_800800D4(int);
extern void fn_80080388(f32, f32, f32, f32);
extern void fn_800804F4(u8);
extern void fn_80080308(void);
extern void fn_800068A0(void*, const char*);
extern void fn_80006A2C(void*);
extern void fn_80079474(void*);

static inline void FlakeDraw(Flake* f) {
    int w = 0x50;
    if (f->size < 8) {
        w = 0x6E;
    }
    f32 fw = w;
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, fw, 1.0f);
    fn_8007E374(lbl_804CB888, 6, 0x10);
    if (f->tint != NULL) {
        fn_8007E7DC(*f->tint);
    }
    fn_8007E164();
    fn_800800D4(1);
    fn_80080388(f->x >> 16, f->y >> 16, f->size, f->size);
    fn_800804F4(f->alpha);
    fn_80080308();
    fn_8007E154();
    fn_8007E7DC(0xFF);
    fn_8007E164();
    f->x += f->vx;
    f->y += f->vy;
    if (f->x < -0x80000) {
        f->x = 0x2600000;
    }
    if (f->x > 0x2610000) {
        f->x = -0x70000;
    }
    if (f->y > 0x1220000) {
        f->life = -1;
    }
}

void fn_8014D370(FlakeProc* p) {
    int n = 0;
    if (p->f[0].life >= 0) {
        n++;
        FlakeDraw(&p->f[0]);
    }
    if (p->f[1].life >= 0) {
        n++;
        FlakeDraw(&p->f[1]);
    }
    if (p->f[2].life >= 0) {
        n++;
        FlakeDraw(&p->f[2]);
    }
    if (n == 0) {
        fn_80081A90(p);
    }
}

void fn_8014D7F0(void) { fn_800068A0(&lbl_804CB888, "zmap/common.tpl"); }
void fn_8014D800(void) { fn_80006A2C(&lbl_804CB888); }

void fn_8014DC08(void) { fn_800068A0(&lbl_804CB888, "zmap/common.tpl"); }

void fn_8014DC18(Proc* p) {
    fn_80006A2C(&lbl_804CB888);
    fn_80079474(*(void**)(p + 1));
}

}
