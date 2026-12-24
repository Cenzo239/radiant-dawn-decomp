#include "game/rE_800E5DE4/onbtwin.h"
/* The icons over the units: no damage (0x800EDBB8..), a miss (0x800EDF7C..) and the change of the HP (0x800EE324..,
 * drawn by fn_800EE324.cpp). The names of the three processes stand one by one in .rodata, before the string pool
 * (lbl_80367458) that starts with the file name. */
#pragma pool_strings on
#pragma readonly_strings on

#if TARGET_PC
extern FE10_PROTO void fn_80011B90(void *, Vec*, Vec*);
extern FE10_PROTO void fn_8007E374(void*, void *, int);
extern FE10_PROTO void fn_80177284(int, OnBtIcon*);
#else
extern void fn_80011B90(int, Vec*, Vec*);
extern void fn_8007E374(void*, int, int);
extern void fn_80177284(void (*)(OnBtIcon*), OnBtIcon*);
#endif
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32, f32, f32, f32);
extern void fn_8007E7DC(u8);
extern void fn_8007E7F4(void);
extern void fn_800800D4(int);
extern void fn_80080308(void);
extern void fn_80080430(f32, f32, f32, f32, f32, f32);
extern void fn_80080578(int);
extern f32 fn_8001EBC8(int, f32, f32, f32, f32);
extern f32 fn_8001EF44(int, int, f32, f32);
extern void* fn_80081194(void* script, void* parent);
extern void fn_8023F880(const char*);

static inline void OnBtIcon_SetPos(OnBtIcon* m, Vec v) {
    m->pos.x = v.x;
    m->pos.y = v.y;
    m->pos.z = v.z;
}

/* Called for every icon there is: leaves in *z a depth in front of all of them. */
int fn_800EDB98(OnBtIcon* m, s32* z) {
    if (*z >= m->z) {
        *z = m->z - 1;
    }
    return 0;
}

void fn_800EDBB8(OnBtIcon* m) {
    Vec s;
    fn_80011B90(0, &m->pos, &s);
    fn_8007E154();
    fn_8007E4E4(s.x, s.y + m->ofs, m->z, 1.0f);
    fn_8007E374(m->cms, 0x1C, 0x11);
    fn_8007E7DC(m->alpha);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080430(-64.0f, 0.0f, 0.0f, 0.0f, 128.0f, 24.0f);
    fn_80080578(0);
    fn_80080308();
    fn_8007E7F4();
}

void fn_800EDC80(OnBtIcon* m) {
    m->timer = 0;
    m->alpha = 0xFF;
    m->cms = fn_8001D3B4("window/onbtlwin.cms");
    fn_80177284(fn_800EDBB8, m);
}

void fn_800EDCD8(OnBtIcon* m) {
    fn_8001D424(m->cms);
}

/* Bounce-in: ofs follows a parabola over 8 frames. */
void fn_800EDCE0(OnBtIcon* m) {
    f32 k = 4.0f;
    f32 r;
    m->timer++;
    r = fn_8001EBC8(2, 0.0f, 2.0f * k, 8.0f, m->timer);
    m->ofs = (r - k) * (r - k) - k * k;
    if (m->timer >= 8) {
        m->timer = 0;
        fn_80083B78(m);
    }
}

/* Fade: alpha 255 -> 0 over 12 frames. */
void fn_800EDD88(OnBtIcon* m) {
    m->timer++;
    m->alpha = fn_8001EF30(255.0f, 0.0f, 12.0f, m->timer);
    if (m->timer >= 0xC) {
        m->timer = 0;
        fn_80083B78(m);
    }
}

#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off
void* lbl_80384E00[17] = {
    (void*)0x2003, (void*)"E_NoDamageIcon",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800EE77C, /* reads the images */
    (void*)0x2015, (void*)fn_800EE78C, /* waits for them */
    (void*)0x2004, (void*)fn_800EDCD8,
    (void*)0x200F, (void*)fn_800EDC80,
    (void*)0x201A, (void*)fn_800EDCE0,
    (void*)0x14100A,
    (void*)0x201A, (void*)fn_800EDD88,
    0,
};
#pragma pop
#endif

void fn_800EDE14(Vec* pos, void* parent) {
    s32 w = 500;
    s32 z;
    OnBtIcon* m;
    fn_800893E4(lbl_80384E00, fn_800EDB98, &w);
    z = w;
    m = fn_80081050(lbl_80384E00, parent);
    OnBtIcon_SetPos(m, *pos);
    m->z = z;
    m->n = 0;
    m->b60 = 0;
}

void fn_800EDEC8(
#if TARGET_PC
fe10_vec3 posv, void* parent
#else
Vec* pos, void* parent
#endif
) {
#if TARGET_PC
    Vec* pos = (Vec*)&posv;
#endif
    s32 w = 500;
    s32 z;
    OnBtIcon* m;
    fn_800893E4(lbl_80384E00, fn_800EDB98, &w);
    z = w;
    m = fn_80081194(lbl_80384E00, parent);
    OnBtIcon_SetPos(m, *pos);
    m->z = z;
    m->n = 0;
    m->b60 = 0;
}

void fn_800EDF7C(OnBtIcon* m) {
    Vec s;
    fn_80011B90(0, &m->pos, &s);
    fn_8007E154();
    fn_8007E4E4(s.x + m->ofs, s.y, m->z, 1.0f);
    fn_8007E374(m->cms, 0x1D, 0x11);
    fn_8007E7DC(m->alpha);
    fn_8007E164();
    fn_800800D4(1);
    fn_80080430(-28.0f, 0.0f, 0.0f, 0.0f, 56.0f, 24.0f);
    fn_80080578(0);
    fn_80080308();
    fn_8007E7F4();
}

void fn_800EE044(OnBtIcon* m) {
    m->timer = 0;
    m->alpha = 0xFF;
    m->cms = fn_8001D3B4("window/onbtlwin.cms");
    m->ofs = -32.0f;
    fn_80177284(fn_800EDF7C, m);
}

void fn_800EE0A4(OnBtIcon* m) {
    fn_8001D424(m->cms);
}

void fn_800EE0AC(OnBtIcon* m) {
    m->timer++;
    m->ofs = fn_8001EBC8(2, -32.0f, 0.0f, 8.0f, m->timer);
    if (m->timer >= 8) {
        m->timer = 0;
        fn_80083B78(m);
    }
}

void fn_800EE130(OnBtIcon* m) {
    m->timer++;
    m->alpha = fn_8001EF30(255.0f, 0.0f, 12.0f, m->timer);
    if (m->timer >= 0xC) {
        m->timer = 0;
        fn_80083B78(m);
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_80384E44[17] = {
    (void*)0x2003, (void*)"E_MissIcon",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800EE77C,
    (void*)0x2015, (void*)fn_800EE78C,
    (void*)0x2004, (void*)fn_800EE0A4,
    (void*)0x200F, (void*)fn_800EE044,
    (void*)0x201A, (void*)fn_800EE0AC,
    (void*)0x14100A,
    (void*)0x201A, (void*)fn_800EE130,
    0,
};
#pragma pop
#endif

void fn_800EE1BC(
#if TARGET_PC
fe10_vec3 posv, void* parent
#else
Vec* pos, void* parent
#endif
) {
#if TARGET_PC
    Vec* pos = (Vec*)&posv;
#endif
    s32 w = 500;
    s32 z;
    OnBtIcon* m;
    fn_800893E4(lbl_80384E44, fn_800EDB98, &w);
    z = w;
    m = fn_80081050(lbl_80384E44, parent);
    OnBtIcon_SetPos(m, *pos);
    m->z = z;
    m->n = 0;
    m->b60 = 0;
}

void fn_800EE270(Vec pos, void* parent) {
    s32 w = 500;
    s32 z;
    OnBtIcon* m;
    fn_800893E4(lbl_80384E44, fn_800EDB98, &w);
    z = w;
    m = fn_80081194(lbl_80384E44, parent);
    OnBtIcon_SetPos(m, pos);
    m->z = z;
    m->n = 0;
    m->b60 = 0;
}

void fn_800EE48C(OnBtIcon* m) {
    m->timer = 0;
    m->ofs = 0.0f;
    m->alpha = 0;
    m->cms = fn_8001D3B4("window/onbtlwin.cms");
    fn_80177284(fn_800EE324, m);
}

void fn_800EE4E8(OnBtIcon* m) {
    fn_8001D424(m->cms);
}

void fn_800EE4F0(OnBtIcon* m) {
    m->timer++;
    m->ofs = -fn_8001EF44(0xC, m->timer, 0.0f, 20.0f);
    m->alpha = fn_8001EF30(0.0f, 255.0f, 12.0f, m->timer);
    if (m->timer >= 0xC) {
        m->timer = 0;
        fn_80083B78(m);
    }
}

void fn_800EE598(OnBtIcon* m) {
    m->timer++;
    m->alpha = fn_8001EF30(255.0f, 0.0f, 16.0f, m->timer);
    if (m->timer == 0x10) {
        fn_80083B78(m);
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_80384E88[17] = {
    (void*)0x2003, (void*)"E_DamageIcon",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_800EE77C,
    (void*)0x2015, (void*)fn_800EE78C,
    (void*)0x2004, (void*)fn_800EE4E8,
    (void*)0x200F, (void*)fn_800EE48C,
    (void*)0x201A, (void*)fn_800EE4F0,
    (void*)0x1E100A,
    (void*)0x201A, (void*)fn_800EE598,
    0,
};
#pragma pop
#endif

/* The icon with the change n of the HP, green if they rise and red if they fall; nothing if they stay. */
void fn_800EE61C(
#if TARGET_PC
const Vec* posp, int n, void* parent
#else
Vec pos, int n, void* parent
#endif
) {
#if TARGET_PC
    Vec pos = *posp;
#endif
    s32 w;
    s32 z;
    OnBtIcon* m;
    if (n) {
        w = 500;
        fn_800893E4(lbl_80384E88, fn_800EDB98, &w);
        z = w;
        m = fn_80081050(lbl_80384E88, parent);
        OnBtIcon_SetPos(m, pos);
        m->z = z;
        m->n = n;
        m->b60 = 0;
    }
}

void fn_800EE6CC(Vec pos, int n, void* parent) {
    s32 w;
    s32 z;
    OnBtIcon* m;
    if (n) {
        w = 500;
        fn_800893E4(lbl_80384E88, fn_800EDB98, &w);
        z = w;
        m = fn_80081194(lbl_80384E88, parent);
        OnBtIcon_SetPos(m, pos);
        m->z = z;
        m->n = n;
        m->b60 = 0;
    }
}

void fn_800EE77C(void) {
    fn_8023F1A0("window/onbtlwin.cms", 0);
}

void fn_800EE78C(void) {
    fn_8023F880("window/onbtlwin.cms");
}
