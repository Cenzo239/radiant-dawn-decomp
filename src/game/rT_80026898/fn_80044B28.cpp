/* Battle map: the state of the running unit command (lbl_803CA870) and callbacks of the command menu's script
   (fn_80044E3C.cpp). fn_80044B28, which starts a change over b milliseconds, may belong to another original file. */
#include "game/rT_80026898/types.h"
#pragma use_lmw_stmw on
extern "C" {
extern GameState lbl_803CAB38;
extern u8 lbl_803CB770[];
extern u8 lbl_803EC898[];
extern void* lbl_804CA5B8;
void fn_80114D00(void*);
#if TARGET_PC
FE10_PROTO void fn_801484B4(p32arg);
#else
void fn_801484B4(int);
#endif
void fn_80103D50(Unit*, int);
Slot* fn_8012759C(Unit*);
#if TARGET_PC
FE10_PROTO char * fn_80110F08(Slot*);
FE10_PROTO void fn_800310E4(p32arg, int, int, int);
#else
int fn_80110F08(Slot*);
void fn_800310E4(int, int, int, int);
#endif
void* fn_80066130(void*, int, int, int);
Slot* fn_80066D18(void*);
Slot* fn_80044FD0(CmdState*);
void fn_8011196C(Unit*, void*, void*);
u8 fn_8012408C(Unit*);
void fn_8017F44C(void*, int, int);
int fn_8011B77C(void*, void*);
Slot* fn_80127648(Unit*);
u32* fn_801116B8(Slot*);
int fn_80109348(void*);
void fn_80126EB0(Unit*, int, int);
void fn_800F39DC(Unit*);

void fn_80044B28(u8* p, f32 a, f32 b) {
    b /= 16.666666f;
    *(int*)(p + 0x10) = 0;
    *(f32*)(p + 0x1c) = *(f32*)(p + 0x18);
    *(f32*)(p + 0x20) = a;
    *(int*)(p + 0x14) = b;
}

void fn_80044B60(void) {
    fn_80103D50(lbl_803CA870.unit, -1);
}

void fn_80044B70(void) {
    if (lbl_803CA870.unit2) fn_80103D50(lbl_803CA870.unit2, -1);
}

void fn_80044B90(void) {
    fn_800310E4(fn_80110F08(fn_8012759C(lbl_803CA870.unit)), 0, 0x28, 0);
}

void fn_80044BCC(void) {
    fn_800310E4(fn_80110F08(fn_80066D18(fn_80066130(lbl_803CB770, lbl_803CA870.unit->x102, (s8)*(u8*)&lbl_803CA870.unit->y103, 7))), 0, 0x28, 0);
}

void fn_80044CE8(void* a) {
    Slot* s = fn_80044FD0(&lbl_803CA870);
    fn_8011196C(lbl_803CA870.unit, s->data, a);
}

void fn_80045120(CmdState* s, Unit* u) {
    s->unit = u;
    s->x0 = u->x102;
    s->y0 = u->y103;
    s->f15 = fn_8012408C(u);
    s->unit2 = 0;
    s->action = 0;
    SB(s->item) = -1;
    SB(s->cx) = -1;
    SB(s->cy) = -1;
    SB(s->x) = -1;
    SB(s->y) = -1;
    s->f16 = 0;
    fn_8017F44C(&s->f18, 0, 0x10);
    s->f28 = 0;
    (lbl_803EC898 + ((s8)s->x0 + ((s8)s->y0 << 6)))[0xd] = 0;
}

void fn_800451D4(CmdState* s, Unit* u) {
    s->unit = u;
    s->x0 = u->x102;
    s->y0 = u->y103;
    s->f15 = fn_8012408C(u);
    s->unit2 = 0;
    s->action = 0;
    SB(s->item) = -1;
    s->cx = u->x102;
    s->cy = u->y103;
    SB(s->x) = -1;
    SB(s->y) = -1;
    s->f16 = 0;
    fn_8017F44C(&s->f18, 0, 0x10);
    s->f28 = 0;
}

int fn_80045274(CmdState* s) {
    Unit* u = s->unit;
    if (fn_8011B77C(u->x12c, lbl_804CA5B8) == 0) {
        Slot* it = fn_80127648(u);
        if (it == 0 || it->data == 0 || !(*fn_801116B8(it) & 0x400)) return 0;
    }
    if ((s8)s->f16 != 0) return 0;
    if (s->f15 == 0) return 0;
    switch (s->action) {
    case 1:
    case 0xd:
    case 0xe:
    case 0x25:
    case 0x2a:
    case 0x2d:
    case 0x2e:
        return 0;
    }
    if (u->s114 == 0) return 0;
    if (u->f4[8] != lbl_803CAB38.side) return 0;
    return fn_80109348(u->x110) == 0;
}

void fn_800453CC(CmdState* s) {
    Unit* u = s->unit;
    s->f16 = 1;
    FLAGS(u) &= ~1ULL;
}

void fn_800453FC(CmdState* s) {
    s->x0 = s->unit->x102;
    s->y0 = s->unit->y103;
    s->unit2 = 0;
    s->action = 0;
    SB(s->item) = -1;
    SB(s->cx) = -1;
    SB(s->cy) = -1;
    SB(s->x) = -1;
    SB(s->y) = -1;
    s->f16 = 1;
    fn_8017F44C(&s->f18, 0, 0x10);
    s->f28 = 0;
    (lbl_803EC898 + ((s8)s->x0 + ((s8)s->y0 << 6)))[0xd] = 0;
}

void fn_800454A8(CmdState* s, s8 x, s8 y) {
    fn_80126EB0(s->unit, x, y);
    fn_800F39DC(s->unit);
    s->cx = x;
    s->cy = y;
    if ((s8)s->f16 == 0) {
        s->f15 -= (*(s16**)(lbl_803EC898 + 0x15190))[x + (y << 6)];
    }
}

void fn_8004559C(CmdState* s, int a) {
    if ((s8)s->f16 == 0) s->fd = s->action;
    s->f16 = 0;
    fn_80114D00(lbl_803EC898);
    fn_801484B4(0);
    if (s->unit->s114) {
        s->unit->f388 += (u16)((s8)fn_8012408C(s->unit) - s->f15);
        if (a == 0) FLAGS(s->unit) |= 1ULL;
    }
}
}
