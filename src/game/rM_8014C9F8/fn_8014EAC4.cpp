/* Fog / sand ("E_Sand"): two scrolling layers drawn over the whole screen. fn_8014EAC4 is the process step,
 * fn_8014ECD4 and fn_8014ED80 start the process with their own speeds and alphas.
 * In fn_8014EAC4 the loop walks a Fog* that steps by sizeof(Layer) and reads l->l[0] (the original's
 * strength-reduced pointer starts as a copy of p, offsets 0x30..), which puts the counter's li before the copy. */
#include "game/rM_8014C9F8/types.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80369C30) */

struct Color {
    u8 r, g, b, a;
};

struct Layer {
    s16 x;   /* +0 */
    s16 y;   /* +2 */
    s16 vx;  /* +4 */
    s16 vy;  /* +6 */
    u8 a0;   /* +8 */
    u8 a1;   /* +9 */
};

struct Fog : Proc {
    Layer l[2];     /* 0x30 */
    f32 z;          /* 0x44 */
};

extern "C" {

extern u8* lbl_804CB888;

extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void fn_8007E374(u8*, p32arg, int);
#else
extern void fn_8007E374(u8*, int, int);
#endif
extern void fn_800800D4(int);
extern void fn_80080388(f32, f32, f32, f32);
extern void fn_800803C8(f32, f32, f32, f32);
extern void fn_80080308(void);
extern void fn_80080578(int);
extern void fn_80080940(Color, Color, Color, Color);
extern void fn_800068A0(void*, const char*);

#define WHITE(al) ((Color){0xFF, 0xFF, 0xFF, (al)})

void fn_8014EAC4(Fog* p) {
    int i;
    Fog* l;
    for (i = 0, l = p; i < 2; i++, l = (Fog*)((u8*)l + sizeof(Layer))) {
        l->l[0].x += l->l[0].vx;
        l->l[0].y += l->l[0].vy;
        f32 z = p->z - (f32)i;
        fn_8007E154();
        fn_8007E4E4(0.0f, 0.0f, z, 1.0f);
        fn_8007E374(lbl_804CB888, 5, 0x11);
        fn_8007E164();
        fn_800800D4(3);
        fn_80080388(0.0f, 0.0f, 608.0f, 448.0f);
        fn_800803C8(l->l[0].x / 8, l->l[0].y / 8, 304.0f, 224.0f);
        fn_80080940(WHITE(l->l[0].a0), WHITE(l->l[0].a0), WHITE(l->l[0].a1), WHITE(l->l[0].a1));
        fn_80080578(0);
        fn_80080308();
    }
}

void fn_8014EABC(void);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80386D20[];
#else
/* script of the process: name, free the texture at the end, draw every frame. Its short name string is .sdata2
   (lbl_804CE228), after the colour templates of fn_8014EAC4. */
#pragma push
#pragma pool_strings off
void* lbl_80386D20[] = {(void*)0x2003, (void*)"E_Sand", (void*)0x1007, (void*)0x2004, (void*)fn_8014EABC,
                        (void*)0x201A, (void*)fn_8014EAC4, 0};
#pragma pop
#endif

void fn_8014ECD4(f32 z, void* parent) {
    if (parent == NULL) {
        parent = (void*)3;
    }
    Fog* p = (Fog*)fn_80081050(lbl_80386D20, parent);
    if (z <= 0.0f) {
        z = 898.0f;
    }
    p->z = z;
    p->l[0].vx = -0x10;
    p->l[0].vy = 0;
    p->l[0].a0 = 0x10;
    p->l[0].a1 = 0x20;
    p->l[1].vx = -0x2C;
    p->l[1].vy = 0;
    p->l[1].a0 = 0x20;
    p->l[1].a1 = 0x60;
    fn_800068A0(&lbl_804CB888, "zmap/common.tpl");
}

void fn_8014ED80(f32 z, void* parent) {
    if (parent == NULL) {
        parent = (void*)3;
    }
    Fog* p = (Fog*)fn_80081050(lbl_80386D20, parent);
    if (z <= 0.0f) {
        z = 898.0f;
    }
    p->z = z;
    p->l[0].vx = -2;
    p->l[0].vy = 0;
    p->l[0].a0 = 0;
    p->l[0].a1 = 0x45;
    p->l[1].vx = -6;
    p->l[1].vy = 0;
    p->l[1].a0 = 0;
    p->l[1].a1 = 0x80;
    fn_800068A0(&lbl_804CB888, "zmap/common.tpl");
}

}
