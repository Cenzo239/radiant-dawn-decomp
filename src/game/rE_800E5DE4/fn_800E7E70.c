#include "game/rE_800E5DE4/evproc.h"

/* The strings and floats of this unit are literals: its .rodata pool is lbl_8036707C, its
 * .sdata2 pool starts at lbl_804CD928. */
#pragma pool_strings on
#pragma readonly_strings on

/* The whole pool in DOL order, so that this file alone gets the original string offsets. */
void pool_707c(void) {
    const char* volatile s;
    s = "\x8f""\xf1"""; /* 0x0 */
    s = "SFX_BMP_MISS1"; /* 0x3 */
    s = "\x83""_\x83""\x81""\x81""[\x83""W"; /* 0x11 */
    s = "EID_HEALINGHAND"; /* 0x1a */
    s = "r_hand"; /* 0x2a */
    s = "EID_HEALINGHAND_HEAL"; /* 0x31 */
    s = "\x89""\x9c""\x8b""`\x82""T"; /* 0x46 */
    s = "EID_CHANT"; /* 0x4d */
    s = "EID_BLISS"; /* 0x57 */
    s = "EID_SORROW"; /* 0x61 */
    s = "EID_BRAVE"; /* 0x6c */
    s = "EID_HEAL"; /* 0x76 */
    s = "EID_BOON"; /* 0x7f */
    s = "EID_BLESSING"; /* 0x88 */
    s = "EID_CHANT_H"; /* 0x95 */
    s = "EID_BLISS_H"; /* 0xa1 */
    s = "EID_SORROW_H"; /* 0xad */
    s = "EID_BRAVE_H"; /* 0xba */
    s = "EID_HEAL_H"; /* 0xc6 */
    s = "EID_BLESSING_HEAL"; /* 0xd1 */
    s = "EID_BOON_CURE"; /* 0xe3 */
    s = "EID_EVILEYE_STONE"; /* 0xf1 */
    s = "EID_EVILEYE"; /* 0x103 */
    s = "SFX_BMP_NO_DAMAGE1"; /* 0x10f */
    s = "SFX_BMP_DAMAGE_FINISH1"; /* 0x122 */
    s = "SFX_BMP_DAMAGE_DOWN1"; /* 0x139 */
    s = "EID_CURE"; /* 0x14e */
    s = "EID_POISON_H"; /* 0x157 */
    s = "EID_ATTK1"; /* 0x164 */
    s = "EID_LAVA01"; /* 0x16e */
    s = "EID_LAVA02"; /* 0x179 */
    s = "EID_STATE_RECOVER"; /* 0x184 */
    s = "EID_SHOOTER"; /* 0x196 */
    s = "\x8d""\\\x82""\xa6"""; /* 0x1a2 */
    s = "\x89""\xf1""\x94""\xf0"""; /* 0x1a7 */
    s = "SFX_BMP_DAMAGE_THRUST1"; /* 0x1ac */
    s = "SFX_BMP_DAMAGE_SPECIAL1"; /* 0x1c3 */
    s = "SFX_BMP_ROCK_BREAK2"; /* 0x1db */
    s = "EID_ONAGER"; /* 0x1ef */
    s = "EID_ONAGERSTONES"; /* 0x1fa */
    s = ""; /* 0x20b */
}

void fn_800E7E70(EvProc* p) {
    f32 sx = 0.0f;
    f32 sy = 0.0f;
    int i;
    if (lbl_803E7320.count > 0) {
        f32 ang;
        for (i = 0; i < lbl_803E7320.count; i++) {
            u8* u = fn_800CFB0C(fn_800CFD18(&lbl_803E7320, i));
            sx += (s8)u[0x102];
            sy += (s8)u[0x103];
        }
        sx /= lbl_803E7320.count;
        sy /= lbl_803E7320.count;
        ang = fn_800FB100(p->actor1, 0.5f + sx, 0.5f + sy);
        fn_80102E10(p->actor1, 0x18, 0, ang, 0);
        fn_800D5B20(p->h1);
    }
    fn_800E24F8(p->name);
}

void fn_800E7FC0(EvProc* p) {
    EvCmd* c = fn_800E3A10(p->name, p);
    if (c) {
        fn_800E5878(c, HandleActor(p->h1));
    }
}

void fn_800E801C(EvProc* p) {
    if (p->cb && !p->doneCb) {
        p->doneCb = 1;
        p->cb(p);
    }
}

void fn_800E8048(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_803846C0, parent), cb, "EID_CHANT");
}

void fn_800E8098(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_803846C0, parent), cb, "EID_BLISS");
}

void fn_800E80E8(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_803846C0, parent), cb, "EID_SORROW");
}

void fn_800E8138(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_803846C0, parent), cb, "EID_BRAVE");
}

/* The pool has "EID_HEAL" here: one more starter of this family, which nothing in the game calls
 * and the linker dropped. */
void EvProc_StartHeal(void* parent, void (*cb)(EvProc*));

#pragma push
#pragma force_active off
void EvProc_StartHeal(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_803846C0, parent), cb, "EID_HEAL");
}
#pragma pop

void fn_800E8188(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = fn_80081194(lbl_803846C0, parent);
    fn_800E5DE4(p, cb, "EID_BOON");
    p->unk6E = -1;
}

void fn_800E81EC(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = fn_80081194(lbl_803846C0, parent);
    fn_800E5DE4(p, cb, "EID_BLESSING");
    p->unk6E = -1;
}

void fn_800E8250(EvCmd* c) {
    EvProc* p = c->proc;
    void* a = c->ctl->unkA4;
    s32 n = c->ctl->unkA8;
    if (fn_800E46C4(c, 0)) {
        fn_80103234(a, 1, 0x20, p);
        if (n == 0) {
            if (p->cb && !p->doneCb) {
                p->doneCb = 1;
                p->cb(p);
            }
        }
    }
    fn_800E28E4(c);
}

#pragma push

#pragma use_lmw_stmw on

void fn_800E8304(EvProc* p) {
    int i;
    for (i = 0; i < lbl_803E7320.count; i++) {
        u8* u = fn_800CFB0C(fn_800CFD18(&lbl_803E7320, i));
        EvCmd* c = fn_800E3A10(p->name, p);
        if (c) {
            fn_800E5878(c, u);
            c->ctl->onEvent = fn_800E8250;
            fn_800E4904(c, 0, u);
            fn_800E48F0(c, 1, i);
            c->ctl->flags |= 0x400;
        }
    }
}

#pragma pop

void fn_800E83BC(EvProc* p) {
    int i;
    for (i = 0; i < lbl_803E7320.count; i++) {
        fn_80102928(fn_800CFB0C(fn_800CFD18(&lbl_803E7320, i)), -1, 0x10, 0, 0);
    }
}

void fn_800E8428(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_80384740, parent), cb, "EID_CHANT_H");
}

void fn_800E8478(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_80384740, parent), cb, "EID_BLISS_H");
}

void fn_800E84C8(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_80384740, parent), cb, "EID_SORROW_H");
}

void fn_800E8518(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_80384740, parent), cb, "EID_BRAVE_H");
}

void fn_800E8568(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_80384740, parent), cb, "EID_HEAL_H");
}

void fn_800E85B8(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_80384740, parent), cb, "EID_BLESSING_HEAL");
}

void fn_800E8608(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_80384740, parent), cb, "EID_BOON_CURE");
}

void fn_800E8658(EvProc* p) {
    if (p->cb && !p->doneCb) {
        p->doneCb = 1;
        p->cb(p);
    }
    fn_80103234(HandleActor(p->h2), 1, 0x20, p);
}

void fn_800E86D4(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_80384778, parent), cb, NULL);
}

void fn_800E871C(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onEvent = fn_800E6A10;
    }
    fn_800D6C44(0x32, 0x1E, 0);
}

void fn_800E8834(EvProc* p) {
    fn_800D6C44(0x64, 0x3C, 0);
}

void fn_800E8844(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_803847D0, parent), cb, NULL);
}

static inline void PlayMiss(Handle* h) {
    Vec v;
    Vec w;
    v = fn_800D5B4C(h);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    fn_802549C4("SFX_BMP_MISS1", &w, 0.0f);
}

void fn_800E888C(EvCmd* c) {
    EvProc* p = c->proc;
    EvCmd* e;
    if (fn_800E46C4(c, 0)) {
        if (*(s16*)((u8*)p->unk30 + 2) == 0x70) {
            fn_800EE270(fn_800D5C44(p->h2), p);
            PlayMiss(p->h2);
        } else {
            fn_80103234(HandleActor(p->h2), 1, 0x20, p);
            e = fn_800E3A10("EID_EVILEYE_STONE", p);
            if (e) {
                fn_800E5878(e, HandleActor(p->h2));
            }
        }
        if (p->cb && !p->doneCb) {
            p->doneCb = 1;
            p->cb(p);
        }
    }
    fn_800E28E4(c);
}

void fn_800E89F0(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onEvent = fn_800E888C;
        if (*(s16*)((u8*)p->unk30 + 2) != 0x70) {
            fn_800E24F8("EID_EVILEYE_STONE");
        }
    }
}

void fn_800E8B20(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_80384854, parent), cb, "EID_EVILEYE");
}

void fn_800E8B70(EvProc* p) {
    void* a = HandleActor(fn_800D6840(p->unk30));
    u16 flags = 0x10;
    if (p->u78.b) {
        flags |= 0x20;
    }
    fn_80103CE4(a, flags, p->unk6C, p->unk6D, p);
}

void fn_800E8BE8(s8 a, s8 b, void* parent) {
    EvProc* p = fn_80081194(lbl_80384898, parent);
    fn_800E5DE4(p, NULL, NULL);
    p->unk6C = a;
    p->unk6D = b;
    p->u78.b = 0;
}

void fn_800E8C54(s8 a, s8 b, void* parent) {
    EvProc* p = fn_80081194(lbl_80384898, parent);
    fn_800E5DE4(p, NULL, NULL);
    p->unk6C = a;
    p->unk6D = b;
    p->u78.b = 1;
}

void fn_800E8CC0(EvCmd* c) {
    EvProc* p = c->proc;
    void* m;
    if (fn_800E46C4(c, 0)) {
        m = fn_80135800(fn_8013B9A8(), p->unk6C, p->unk6D, 0x80000, 0x10);
        if (m) {
            GXColor col = {0xFF, 0xFF, 0xFF, 0xFF};
            fn_801CB920(m, p, &col, 0x20);
        }
    }
    if (fn_800E46C4(c, 5)) {
        fn_800FB228(p->actor1, 0);
    }
    fn_800E28E4(c);
}

void fn_800E8D84(EvProc* p) {
    EvCmd* a = EvProc_CreateAnim(p);
    if (a) {
        a->ctl->onEvent = fn_800E8CC0;
        fn_800E57B4(a, p->unk6C, p->unk6D);
    }
}

void fn_800E8EAC(s8 a, s8 b, void* parent) {
    EvProc* p = fn_80081194(lbl_80384900, parent);
    fn_800E5DE4(p, NULL, NULL);
    p->unk6C = a;
    p->unk6D = b;
}

void fn_800E92C8(EvProc* p) {
    UnitObj* u;
    EvCmd* c = fn_800E3A10(p->name, p);
    if (c) {
        u = p->h2->obj;
        fn_800E4904(c, 0, NULL);
        fn_800E4904(c, 1, u);
        fn_800E5BB0(c, u);
        fn_800E49AC(c, p->unk70);
        c->ctl->onEvent = fn_800E8F10;
    }
}

static inline void EvProc_ShowDamage(EvProc* p) {
    Handle* h = p->h2;
    if (StateValid(h, p)) {
        void* a = HandleActor(h);
        if (a) {
            fn_800F6604(a, "\x83""_\x83""\x81""\x81""[\x83""W"); /* "damage" */
        }
    }
    fn_800D5B20(p->h2);
}

void fn_800E9380(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = fn_80081194(lbl_80384980, parent);
    fn_800E5DE4(p, cb, "EID_CURE");
    p->u78.b = 3;
    EvProc_ShowDamage(p);
}

void fn_800E9458(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = fn_80081194(lbl_80384980, parent);
    fn_800E5DE4(p, cb, "EID_POISON_H");
    p->u78.b = 1;
    EvProc_ShowDamage(p);
}

void fn_800E9530(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = fn_80081194(lbl_80384980, parent);
    fn_800E5DE4(p, cb, "EID_ATTK1");
    p->u78.b = 0;
    EvProc_ShowDamage(p);
}

void fn_800E9608(void* parent, void (*cb)(EvProc*)) {
    EvProc* p = fn_80081194(lbl_80384980, parent);
    fn_800E5DE4(p, cb, "EID_ATTK1");
    p->u78.b = 4;
    EvProc_ShowDamage(p);
}

void fn_800E96E0(void* parent, int x, int y, int dmg, int type, void (*cb)(EvProc*)) {
    u8* t = fn_8012FCD0();
    if (t) {
        fn_8012F5CC(t, 2);
        if (*(f32*)(t + 8) < 40.0f) {
            *(f32*)(t + 8) = 40.0f;
        }
    }
    if (type == 0) {
        SpawnDamageFx("EID_LAVA01", parent, x, y, dmg);
    } else if (*(s32*)(lbl_803C8E80 + 0x3F0)) {
        EvProc* p = fn_80081194(lbl_80384980, parent);
        fn_800E5DE4(p, cb, "EID_LAVA02");
        p->u78.b = 2;
        EvProc_ShowDamage(p);
        p->unk70 = dmg;
    } else {
        SpawnDamageFx("EID_LAVA02", parent, x, y, dmg);
    }
}

void fn_800E990C(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_80384300, parent), cb, "EID_STATE_RECOVER");
}

void fn_800E995C(void* parent, void (*cb)(EvProc*)) {
    fn_800E5DE4(fn_80081194(lbl_80384300, parent), cb, "EID_STATE_RECOVER");
}

/* Shooter (ballista/onager) event: 0x78 = map object, 0x7C/0x7D = its
 * position, 0x7E/0x7F = target position. */
void fn_800E99AC(EvProc* p) {
    ShooterCfg* cfg = &lbl_803CA870;
    s16 kind;
    char* s;
    p->unk6C = cfg->x;
    p->unk6D = cfg->y;
    kind = *(s16*)((u8*)p->unk30 + 2);
    p->u78.p = fn_80135A54(fn_8013B9A8(), p->unk6C, p->unk6D, 0x8000, 0);
    if (!p->u78.p) {
        fn_80083DC4(p, 0x63);
        return;
    }
    p->unk7C = p->u78.p[1];
    p->unk7D = p->u78.p[2];
    p->unk7E = cfg->tx;
    p->unk7F = cfg->ty;
    fn_800E24F8("EID_SHOOTER");
    s = fn_800D621C(p->unk30);
    if (s) {
        fn_800E24F8(s);
    }
    fn_800F6604(HandleActor(p->h2), "\x8d""\\\x82""\xa6"); /* "stance" */
    switch (kind) {
    case 0x6E:
    case 0x6F:
        fn_800F6604(HandleActor(p->h2), "\x83""_\x83""\x81""\x81""[\x83""W"); /* "damage" */
        break;
    case 0x70:
        fn_800F6604(HandleActor(p->h2), "\x89""\xf1""\x94""\xf0"); /* "dodge" */
        break;
    }
}

void fn_800E9B28(EvProc* p) {
    p->unk70 = fn_80176A4C(p->unk7C, p->unk7D, p->unk7E, p->unk7F);
    fn_801CAD54(p->u78.p, p, 0x14, p->unk70);
    fn_80102C6C(HandleActor(p->h2), "\x8d""\\\x82""\xa6", 0x10, 0, 0); /* "stance" */
    fn_801030B8(HandleActor(p->h2), p->unk7C, p->unk7D, 0x18, 0, 0);
    fn_801030B8(HandleActor(p->h1), p->unk7C, p->unk7D, 0x18, 0, 0);
}

void fn_800E9CAC(EvProc* p) {
    fn_801CA2C4(p->u78.p);
    fn_801CAA24(p->u78.p, 0, 0);
    fn_800620A8(lbl_803CAB38, p->unk7E, p->unk7F);
}

void fn_800E9D38(EvProc* p) {
    u32* f = (u32*)(p->u78.p + 0x14);
    if (fn_80008C98(f, 0x12)) {
        fn_80083B78(p);
    } else if (*f & 2) {
        fn_80083B78(p);
    }
}

void fn_800E9DA4(EvCmd* c) {
    GXColor col = {0x80, 0x80, 0x80, 0x40}; /* lbl_804CD94C */
    fn_8000987C(c->ctl->unk0, &col);
}

