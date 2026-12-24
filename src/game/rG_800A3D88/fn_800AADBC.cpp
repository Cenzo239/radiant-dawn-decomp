#include "game/rG_800A3D88/chr.h"
extern "C" {
struct SA { u8 pad[0x88]; void* m88; };
struct R54 { u8 pad[0x54]; s8 m54; };
struct R88 { u8 pad[0xB]; s8 mB; };
void* fn_801D0214(void*, int);
#if TARGET_PC
FE10_PROTO R54* fn_800A93B8(SA*, ptr32<const void>);
#else
R54* fn_800A93B8(SA*, void*);
#endif
int fn_801CFDEC(void*, int);
int fn_801D012C(void*, int);
void* fn_801D009C(void*, int);
void fn_801CE2F4(void*, int, SA*);
#define SceneGlobal SceneGlobalX
struct SceneGlobal { u8 p[0x15EC]; u32 flags; };
extern SceneGlobal lbl_803C8E80;
void fn_800AADBC(SA* p, int k) {
    int c = fn_800A93B8(p, fn_801D0214(p->m88, k))->m54;
    if ((fn_801CFDEC(p->m88, k) == 0 || ((R88*)p->m88)->mB == 1) && fn_801D012C(p->m88, k) != 0) {
        void* q = fn_801D009C(p->m88, k);
        int v = 0;
        if (c == 0) v = 5;
        if (c == 1) {
            v = 6;
            if (lbl_803C8E80.flags & 0xC00000) v = 10;
        }
        fn_801CE2F4(q, v, p);
    }
}
struct Hh { u16 pad0[4]; u16 m8; };
struct In { u8 pad[0x18]; u32 m18; f32 m1c, m20, m24; u8 p28[0x9C-0x28]; u32 m9c; u8 pa0[4]; Chr* a4; u8 pa8[8]; void* mb0; u8 pb4[0xC4-0xB4]; Hh* c4; };
struct PA { u8 pad[0x30]; In* m30; };
Vec fn_800B3824(Chr*, int);
Vec fn_800B377C(Chr*, int);
void fn_800E48C8(PA*, Vec*);
f32 fn_8001E064(s16);
void fn_800E49AC(PA*, f32);
void fn_800AAE94(PA* p) {
    Chr* c = p->m30->a4;
    if (p->m30->c4->m8 & 0x80) {
        Vec w = fn_800B3824(c, -1);
        fn_800E48C8(p, &w);
        fn_800E49AC(p, fn_8001E064(c->m58));
    }
}
void fn_800AAF20(PA* p) {
    Chr* c = p->m30->a4;
    if (!(p->m30->c4->m8 & 0x80)) {
        Vec w = fn_800B377C(c, -1);
        fn_800E48C8(p, &w);
        fn_800E49AC(p, fn_8001E064(c->m58));
    }
}
struct FW { u8 p[0x34]; struct { u8 p[0x20]; u16 m20; }* m34; u8 p38[0x48-0x38]; u32 m48; };
extern const f32 lbl_804CD560;
void fn_800C4EDC(f32, FW*, int, int, int, int);
void fn_800C57B0(f32, FW*, int, int, int, int, int);
void fn_800C5A34(f32, FW*, int, int, int, int, int, int);
}
