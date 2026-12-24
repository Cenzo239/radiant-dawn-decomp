#include "game/rB_8002E1C4/battle.h" /* Spec (and types.h of this region) */
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_803619D0) */
#pragma use_lmw_stmw on
extern "C" {
/* Scaffolding: sets the offsets of the unit's string pool in this file, not game code. It is not force_active, so
   the linker strips it, and it has a name of its own. */
#pragma push
#pragma force_active off
void StringPool_80048260(const char** p) {
    p[0] = "EID_ENCOUNT";
    p[1] = "SFX_SYS_BIKKURI_MARK1";
    p[2] = "IID_REST";
    p[3] = "IID_LIVE";
    p[4] = "IID_FLUTTER";
    p[5] = "IID_TREASUREKEY";
    p[6] = "IID_SPRT_HEAL";
    p[7] = "IID_SPRT_HEAL_SP";
    p[8] = "%s%s#P%03X";
    p[9] = "MNT_BROKEN";
    p[10] = "SFX_FF_ITEM_LOST1";
    p[11] = "CONVERSATION_MINI_YELL_DATA";
}
#pragma pop

void fn_800761F0(void*);
int fn_8012E9B4(Unit*, Unit*);
u8 fn_8012E8BC(Unit*, int);
void fn_8012E440(Unit*, int, int);
void fn_80250D64(int, f32, f32);
void fn_80031728(void*, void*, Unit*);
void fn_80031854(void*, void*, Unit*);
void fn_8006CCAC(void*, Unit*, int, void*, int);
void fn_8012A0F4(Unit*, void*);
void fn_8012A80C(Unit*, int);
void fn_8002BCC4(void*);
int fn_80030D84(void*);
void fn_80103D50(void*, int);
Cell* fn_800CFD18(void*, int);
Unit* fn_800CFB0C(Cell*);
void fn_8010904C(void*);
void* fn_8010B228(const char*);
void fn_8003A664(Unit*, void*);
void fn_8003A3BC(Unit*, void*);
void fn_80026CD8(void*, Unit*, int);
void fn_80026C44(void*, Unit*, Unit*);
void fn_8002C170(void*);
#if TARGET_PC
FE10_PROTO void fn_8002C1C4(ptr32<const void>, int);
#else
void fn_8002C1C4(void*, int);
#endif
void fn_800E8188(void*, void*);
void fn_800E81EC(void*, void*);
void fn_800E8048(void*, void*);
void fn_800E8098(void*, void*);
void fn_800E8428(void*, void*);
void fn_800E8478(void*, void*);
void fn_8011E3A0(Unit*, int);
u8 fn_80123998(Unit*);
void fn_80108A20(void*, Unit*, int);
#if TARGET_PC
FE10_PROTO void fn_800484AC(ptr32<const void>);
FE10_PROTO void fn_800485B8(ptr32<const void>);
#else
void fn_800484AC(void*);
void fn_800485B8(void*);
#endif
void fn_800CFB34(void*);
#if TARGET_PC
FE10_PROTO void fn_800CFC50(void*, int, int, int, p32arg);
#else
void fn_800CFC50(void*, int, int, int, u32);
#endif
Cell* fn_800CFCB4(void*, int, int);
void fn_8003B0F4(Unit*);
void fn_8003B148(Unit*);
f32 fn_801072E4(Unit*);
f32 fn_80107444(Unit*);

void fn_800E84C8(void*, void*);
void fn_800E8518(void*, void*);
void fn_800E8568(void*, void*);
void fn_80128558(Unit*, int);
s16 fn_801237EC(Unit*);
void fn_80126D9C(Unit*, int);
Cell* fn_8002C738(void*);
Cell* fn_8002C590(void*);
#if TARGET_PC
FE10_PROTO void fn_80186DAC(void*, p32arg);
#else
void fn_80186DAC(void*, int);
#endif
int fn_800F7724(Unit*);
int fn_8011F428(Unit*);
#if TARGET_PC
FE10_PROTO void fn_80103A20(Unit*, p32arg);
FE10_PROTO void fn_801039E8(Unit*, p32arg);
#else
void fn_80103A20(Unit*, int);
void fn_801039E8(Unit*, int);
#endif
int fn_800D7D74(int);
int fn_800A026C(int);
#if TARGET_PC
FE10_PROTO void fn_8010301C(Unit*, Unit*, int, int, p32arg);
#else
void fn_8010301C(Unit*, Unit*, int, int, int);
#endif
void fn_80081194(void*, void*);
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_8037AF80[];
#else
/* Callbacks of the process scripts that other files define. */
void fn_80047B18(void* p);
void fn_80047DCC(void* p);
void fn_8004806C(void* p);
void fn_80048168(void* p);
void fn_80044E4C(int p);
void fn_80044E88(int p);
void fn_80044ED8(void* p);
int fn_800473A0(void* p);
int fn_800474C8(void* p);
int fn_8004763C(int p);
int fn_80047750(int p);
void fn_800477E8(void);
int fn_800477F8(int p);
void fn_800478A4(void);
int fn_800478B4(void* p);
void fn_80049558(void);
void fn_800496F8(int p);
void fn_800497D8(int p);
void fn_80049814(s8* p);
void fn_80049830(s8* p);
void fn_80049A0C(s8* p);
void fn_80049AB4(s8* p);
void fn_80049E2C(int p);
void fn_8004A278(int p);
int fn_8009F958(int p);
int fn_8009FB28(int p);
int fn_8009F1A8(void* p);
int fn_8009EEEC(void* p);
int fn_800A1D40(void);
void fn_80053A7C(void);
#endif
extern u8 lbl_803CB770[];
struct Tile { u8 pad[4]; u8 b4; u8 b5; };
Tile* fn_80066130(void*, int, int, int);
void fn_80111B34(Item*);
void fn_80111C24(Item*, int);
void* fn_8010B204(int);
void fn_80110BB4(Item*, void*);
void fn_80027228(void*, Unit*, Item*);
int fn_8028DB44(int);
void fn_8005524C(void*);
void fn_80026E64(void*, Item*);
void fn_8002B2AC(void*, int, int);
void fn_8006C440(void*);
void fn_8006DE18(void*);
void fn_800262D8(void*);
void fn_800A04C8(void*, int, int, int);
void fn_80083DC4(void*, int);
void fn_8002BE64(void*, int);
#if TARGET_PC
FE10_PROTO void fn_800E9608(void*, p32arg);
#else
void fn_800E9608(void*, int);
#endif
void fn_8002BF40(void*, int);
void fn_8006C8E0(void*, int);
#if TARGET_PC
FE10_PROTO void fn_800E7DDC(void*, p32arg);
#else
void fn_800E7DDC(void*, int);
#endif
int fn_80121DEC(Unit*);
u8 fn_801209D0(Unit*, Unit*);
#if TARGET_PC
FE10_PROTO ptr32<void> fn_80026950(u8);
#else
void* fn_80026950(u8);
#endif
#if TARGET_PC
FE10_PROTO void fn_8002C06C(void*, ptr32<const void>);
#else
void fn_8002C06C(void*, void*);
#endif
void fn_800E8B20(void*, void*);
void fn_80049CF4(void*);
void fn_801288D4(Unit*);
u8 fn_801107C0(void*, Unit*);
void fn_80055DD8(void*);
void fn_8011E414(Unit*);
void fn_8005627C(void*);

void fn_80048260(void** p) {
    int r;
    if (p[0xc]) fn_800761F0(p[0xc]);
    if (p[0xd]) fn_800761F0(p[0xd]);
    r = (s8)fn_8012E9B4(lbl_803CA870.unit, lbl_803CA870.unit2);
    fn_8012E440(lbl_803CA870.unit, r, fn_8012E8BC(lbl_803CA870.unit, r));
    fn_80250D64(6, 1.0f, 1000.0f);
}

#if !TARGET_PC
/* From here on the process scripts of the unit's actions, each behind the functions it calls. The strings of an
   initialiser are objects of their own, not part of the unit's pool. */
#pragma push
#pragma pool_strings off
/* Action 78: a short talk of the two units, from their entry in the table CONVERSATION_MINI_YELL_DATA */
void* lbl_8037AED0[] = {
    (void*)0x2003, (void*)"E_GreetSeq",
    (void*)0x54911001,                 /* a label that no goto uses */
    (void*)0x2004, (void*)fn_80048260, /* frees the two files, notes the talk for the support level */
    (void*)0x200F, (void*)fn_80047B18, /* requests the sound file of each unit */
    (void*)0x201A, (void*)fn_80047DCC, /* waits until both are loaded */
    (void*)0x200F, (void*)fn_8004806C, /* the text of the unit */
    (void*)0x200F, (void*)fn_80048168, /* the text of the other one */
    0,
};
#pragma pop
#endif

void fn_80048304(u8* p) {
    void* q = *(void**)(p + 0x54);
    if (lbl_803CA870.unit->f4[8] != 1) {
        fn_80031728(q, p, lbl_803CA870.unit);
    } else {
        fn_80031854(q, p, lbl_803CA870.unit);
    }
}

void fn_80048334(void* p) {
    fn_8006CCAC(lbl_803C8E80, lbl_803CA870.unit, 0xa, p, 1);
}

static inline u8* section(int i) {
    switch (i) {
    case 0: return lbl_803C8E80;
    case 1: return lbl_803C8E80 + 0x4a0;
    case 2: return lbl_803C8E80 + 0x940;
    }
    return 0;
}

void fn_80048354(u8* p) {
    int i;
    u8* s = *(u8**)(p + 0x54);
    Unit* u = lbl_803CA870.unit;
    Unit* u2 = lbl_803CA870.unit2;
    s[5] &= ~0x40;
    s[5] &= ~0xC;
    fn_8012A0F4(u, s);
    fn_8012A80C(u2, (s8)lbl_803CA870.item);
    fn_8002BCC4(lbl_803C8E80);
    for (i = 0; i < 2; i++) {
        u8* q = section(i);
        if (fn_80030D84(q) == 0 && *(void**)(q + 0x3f0)) {
            fn_80103D50(*(void**)(q + 0x3f0), 0x10);
        }
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
/* Action 17: the unit steals the slot that fn_8004564C leaves at +0x54 of the process */
void* lbl_8037AF08[] = {
    (void*)0x2003, (void*)"E_StealSeq",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80048304, /* message MNT_STLI_P or MNT_STLI_E */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80048334, /* 10 experience */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80048354, /* the item changes hands */
    0,
};
#pragma pop
#endif

void fn_8004844C(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        fn_8010904C(fn_800CFB0C(fn_800CFD18(lbl_803E7320, i))->x110);
    }
}

void fn_800484B8(Unit** p, void* proc) {
    Unit* u = *p;
    fn_8003A664(u, fn_8010B228("IID_REST"));
    if (*(int*)lbl_803E7320) {
        fn_80026CD8(lbl_803C8E80, lbl_803CA870.unit, -1);
        fn_8002C170(lbl_803C8E80);
        fn_800E8188(proc, fn_800484AC);
    }
}

void fn_80048548(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        Cell* c = fn_800CFD18(lbl_803E7320, i);
        fn_8011E3A0(fn_800CFB0C(c), c->b);
    }
}

void fn_800485C4(Unit** p, void* proc) {
    Unit* u = *p;
    Cell* c;
    u32 d;
    u8 e;
    u8 b;
    int i;
    fn_8003A3BC(u, fn_8010B228("IID_LIVE"));
    if (*(int*)lbl_803E7320) {
        for (i = 0; i < *(int*)lbl_803E7320; i++) {
            c = fn_800CFD18(lbl_803E7320, i);
            d = c->d;
            e = c->c;
            b = fn_80123998(*p);
            c->a = 3;
            c->b = b;
            c->c = e;
            c->d = d;
        }
        fn_80026CD8(lbl_803C8E80, lbl_803CA870.unit, -1);
        fn_8002C170(lbl_803C8E80);
        fn_800E81EC(proc, fn_800485B8);
    }
}

void fn_8004869C(void) {
    Unit* u2 = lbl_803CA870.unit2;
    fn_80108A20(u2->x110, u2, 1);
    FLAGS(lbl_803CA870.unit) |= 0x1000ULL;
}

void fn_800486E8(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        Unit* u = fn_800CFB0C(fn_800CFD18(lbl_803E7320, i));
        *(u64*)&u->f108 &= ~1ULL;
    }
}

void fn_80048770(void* proc) {
    fn_80026CD8(lbl_803C8E80, lbl_803CA870.unit, -1);
    fn_8002C170(lbl_803C8E80);
    fn_8002C1C4(lbl_803C8E80, 0xa);
    fn_800E8428(proc, fn_800486E8);
}


void fn_800489B4(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        Unit* u = fn_800CFB0C(fn_800CFD18(lbl_803E7320, i));
        u->f37c = fn_801072E4(u);
    }
}

void fn_80048A2C(void* proc) {
    fn_80026CD8(lbl_803C8E80, lbl_803CA870.unit, -1);
    fn_8002C170(lbl_803C8E80);
    fn_8002C1C4(lbl_803C8E80, 0xa);
    fn_800E8478(proc, fn_800489B4);
}

#define WRAP(name, inner, tail) \
void name(void* proc) { \
    fn_80026CD8(lbl_803C8E80, lbl_803CA870.unit, -1); \
    fn_8002C170(lbl_803C8E80); \
    fn_8002C1C4(lbl_803C8E80, 0xa); \
    tail(proc, inner); \
}

void fn_80048C70(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        Unit* u = fn_800CFB0C(fn_800CFD18(lbl_803E7320, i));
        u->f37c = fn_80107444(u);
    }
}

WRAP(fn_80048CE8, fn_80048C70, fn_800E84C8)

void fn_80048F2C(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        fn_80128558(fn_800CFB0C(fn_800CFD18(lbl_803E7320, i)), 0x1e);
    }
}

WRAP(fn_80048F8C, fn_80048F2C, fn_800E8518)

void fn_800491D0(void) {
    int i;
    for (i = 0; i < *(int*)lbl_803E7320; i++) {
        Unit* u = fn_800CFB0C(fn_800CFD18(lbl_803E7320, i));
        fn_80126D9C(u, fn_801237EC(u));
        fn_8010904C(u->x110);
    }
}

WRAP(fn_8004924C, fn_800491D0, fn_800E8568)

#if !TARGET_PC
#pragma push
#pragma pool_strings off
/* After the galdr actions 18, 44, 64 and 66 to 77 (fn_800466B4) */
void* lbl_8037AF38[] = {
    (void*)0x2003, (void*)"PostGalldrer",
    (void*)0x2025, (void*)"E_TaikiToken", /* ends the process of that name */
    (void*)0x2012, (void*)fn_8009F958, /* events of kind 4 */
    (void*)0x2012, (void*)fn_8009FB28, /* events of kind 7 */
    (void*)0x2012, (void*)fn_8009F1A8, /* events of kind 2 */
    (void*)0x2012, (void*)fn_8009EEEC, /* events of kind 1 */
    (void*)0x2012, (void*)fn_800A1D40, /* game over */
    (void*)0x200F, (void*)fn_80053A7C, /* clears lbl_804CB56C */
    (void*)0x100A,
    0,
};
#pragma pop
#endif

void fn_80049490(void) {
    int i;
    for (i = 0; i < 2; i++) {
        Unit* u = *(Unit**)(section(i) + 0x3f0);
        if (u) FLAGS(u) &= ~0x10000000ULL;
    }
}

int fn_80049618(int a) {
    Cell* c = fn_8002C738(lbl_803C8E80);
    if (c == 0) return 0;
    fn_80186DAC(*(void**)((u8*)c + 0x3f0), a);
    return 1;
}

void fn_8004966C(int a) {
    Cell* c = fn_8002C590(lbl_803C8E80);
    if (c) {
        Unit* u = *(Unit**)((u8*)c + 0x3f0);
        if (u && fn_800F7724(u)) {
            if (fn_8011F428(u)) {
                fn_80103A20(u, a);
            } else {
                fn_801039E8(u, a);
            }
        }
    }
}

void fn_80049734(int a) {
    if (fn_800D7D74(a) == 0 && fn_800A026C(a)) {
        Unit* u1 = *(Unit**)(lbl_803C8E80 + 0x3f0);
        Unit* u2 = *(Unit**)(lbl_803C8E80 + 0x890);
        if (u1 && u2) {
            fn_8010301C(u1, u2, 0x18, 0, a);
            fn_8010301C(u2, u1, 0x18, 0, a);
        }
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
/* A battle that fn_8004564C, fn_8004985C, fn_80049EEC or fn_8004A110 has set up */
void* lbl_8037AF80[] = {
    (void*)0x2003, (void*)"E_BattleSeq",
    (void*)0x200F, (void*)fn_80049814,     /* sets the flag 4 of lbl_804CB700 */
    (void*)0x2004, (void*)fn_80049830,     /* and clears it if it was not set before */
    (void*)0x200F, (void*)fn_80049734,     /* events of kind 9; the units turn to each other */
    (void*)0x200F, (void*)fn_80044E4C,     /* the effect pops of the two units */
    (void*)0x200F, (void*)fn_80044E88,     /* shows the battle, on the map or in the battle scene */
    (void*)0x200F, (void*)fn_80044ED8,     /* goes to 0 after the map, to 1 after the scene */
    (void*)0x1001,                         /* 0: after a battle on the map */
    (void*)0x200F, (void*)fn_800497D8,     /* events of kind 11 or 10 if a unit fell */
    (void*)0x200F, (void*)fn_8004966C,     /* a fallen unit leaves the map */
    (void*)0x200F, (void*)fn_800496F8,     /* the experience */
    (void*)0x200F, (void*)fn_80049558,     /* the units take over the result */
    (void*)0x2012, (void*)fn_80049618,     /* class change */
    (void*)0x0002100C,
    (void*)0x00011001,                     /* 1: after the battle scene */
    (void*)0x200F, (void*)fn_800497D8,
    (void*)0x200F, (void*)fn_8004966C,
    (void*)0x0002100C,
    (void*)0x00021001,                     /* 2 */
    (void*)0x2012, (void*)fn_8004763C,     /* message MNT_WL, a weapon level went up */
    (void*)0x2012, (void*)fn_800474C8,     /* message MNT_BROKEN */
    (void*)0x2012, (void*)fn_800473A0,     /* the item a fallen unit leaves */
    (void*)0x200F, (void*)fn_80049490,     /* clears the flag 0x10000000 of both units */
    (void*)0x000A2011, (void*)fn_80047750, /* the attacker's gauge is empty: it changes back */
    (void*)0x200F, (void*)fn_800477E8,     /* the class of that form */
    (void*)0x000A1001,                     /* 10 */
    (void*)0x00142011, (void*)fn_800477F8, /* the same for the defender */
    (void*)0x200F, (void*)fn_800478A4,
    (void*)0x00141001,                     /* 20 */
    (void*)0x2012, (void*)fn_800478B4,     /* sets down the unit that a fallen one carried */
    0,
};
#pragma pop
#endif

void fn_8004984C(void* proc) {
    fn_80081194(lbl_8037AF80, proc);
}

void fn_8004985C(Act* q, void* proc) {
    Item it;
    Tile* t = fn_80066130(lbl_803CB770, (s8)lbl_803CA870.cx, (s8)lbl_803CA870.cy, 7);
    t->b5--;
    fn_80111B34(&it);
    fn_80110BB4(&it, fn_8010B204(t->b4));
    if (q->action == 0x32) {
        fn_80027228(lbl_803C8E80, q->u1, &it);
        *(int*)(lbl_803C8E80 + 0x15e8) = fn_8028DB44(q->x - q->cx) + fn_8028DB44(q->y - q->cy);
        fn_8005524C(proc);
        fn_80111C24(&it, -1);
    } else {
        fn_80026C44(lbl_803C8E80, q->u1, q->u2);
        fn_80026E64(lbl_803C8E80, &it);
        fn_8002B2AC(lbl_803C8E80, q->action, 0);
        fn_8006C440(lbl_803C8E80);
        fn_8006DE18(lbl_803C8E80);
        fn_800262D8(lbl_803C8E80 + 0xde0);
        fn_80081194(lbl_8037AF80, proc);
        fn_80111C24(&it, -1);
    }
}

void fn_800499D4(void* a) {
    if ((s8)lbl_803C8E80[0x5b4] == 0) {
        fn_800A04C8(a, 0, (s8)lbl_803CA870.x, (s8)lbl_803CA870.y);
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
/* Actions 40 and 58: the unit attacks an object of the map */
void* lbl_8037B058[] = {
    (void*)0x2003, (void*)"E_FragSeq",
    (void*)0x200F, (void*)fn_80044E4C,
    (void*)0x200F, (void*)fn_80044E88, /* shows the battle */
    (void*)0x200F, (void*)fn_80049558, /* both sides take over the result */
    (void*)0x2012, (void*)fn_8004763C, /* message MNT_WL */
    (void*)0x2012, (void*)fn_800474C8, /* message MNT_BROKEN */
    (void*)0x200F, (void*)fn_800499D4, /* the event of the tile if the object has no HP left */
    (void*)0x100A,
    0,
};
#pragma pop
#endif

void fn_80049A18(u8* p) {
    if (*(int*)(p + 0x30) >= *(int*)lbl_803E7320) {
        fn_80083DC4(p, 0x63);
    } else {
        Unit* u;
        u = fn_800CFB0C(fn_800CFD18(lbl_803E7320, (*(int*)(p + 0x30))++));
        *(Unit**)(p + 0x34) = u;
        fn_80026CD8(lbl_803C8E80, u, -1);
        fn_8002C170(lbl_803C8E80);
        fn_8002BE64(lbl_803C8E80, -0xa);
        fn_800E9608(p, 0);
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
/* After action 47, a pushed rock: its damage to one hit unit after the other */
void* lbl_8037B098[] = {
    (void*)0x2003, (void*)"E_RocDam",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80049A0C, /* begins with the first */
    (void*)0x1001,                     /* 0 */
    (void*)0x200F, (void*)fn_80049A18, /* hits the next one; goes to 99 after the last */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80049558, /* the unit takes over the result */
    (void*)0x2012, (void*)fn_800478B4, /* sets down the unit that a fallen one carried */
    (void*)0x200F, (void*)fn_80049AB4, /* removes a fallen unit and counts it */
    (void*)0x2025, (void*)"E_TaikiToken",
    (void*)0x2012, (void*)fn_8009FB28, /* as in PostGalldrer */
    (void*)0x2012, (void*)fn_8009F1A8,
    (void*)0x2012, (void*)fn_8009EEEC,
    (void*)0x2012, (void*)fn_800A1D40,
    (void*)0x200F, (void*)fn_80053A7C,
    (void*)0x100A,
    (void*)0x100C,                     /* to 0 */
    (void*)0x00631001,                 /* 99: end */
    0,
};
#pragma pop
#endif

static inline const int& minRef(const int& a, const int& b) {
    return b < a ? b : a;
}

void fn_80049C08(void* proc) {
    int a, b, s;
    fn_80026C44(lbl_803C8E80, lbl_803CA870.unit, lbl_803CA870.unit2);
    fn_8002C170(lbl_803C8E80);
    a = lbl_803CA870.unit->s114 - 1;
    s = lbl_803CA870.unit2->s114;
    b = fn_801237EC(lbl_803CA870.unit2) - s;
    a = minRef(a, b);
    fn_8002BF40(lbl_803C8E80, (s16)a);
    fn_8010904C(lbl_803C8E80 + 0x5b0);
    fn_8006C8E0(lbl_803C8E80, 0xa);
    fn_800262D8(lbl_803C8E80 + 0xde0);
    fn_800E7DDC(proc, 0);
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
/* Action 60: the unit gives HP of its own to the other one */
void* lbl_8037B118[] = {
    (void*)0x2003, (void*)"E_HealHandSeq",
    (void*)0x200F, (void*)fn_80049C08, /* as many as the other one lacks, but it keeps one */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80049558, /* the units take over the result */
    (void*)0x2012, (void*)fn_80049618, /* class change */
    0,
};
#pragma pop
#endif

void fn_80049D54(void* proc) {
    void* r;
    fn_80026C44(lbl_803C8E80, lbl_803CA870.unit, lbl_803CA870.unit2);
    fn_8002C170(lbl_803C8E80);
    r = 0;
    if (fn_80121DEC(lbl_803CA870.unit2) == 0) {
        r = fn_80026950(fn_801209D0(lbl_803CA870.unit, lbl_803CA870.unit2));
    }
    fn_8002C06C(lbl_803C8E80, r);
    fn_8006C8E0(lbl_803C8E80, r ? 0xa : 1);
    fn_800262D8(lbl_803C8E80 + 0xde0);
    fn_800E8B20(proc, fn_80049CF4);
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
/* Action 32 (effect EID_EVILEYE) */
void* lbl_8037B140[] = {
    (void*)0x2003, (void*)"E_EvilEyeSeq",
    (void*)0x200F, (void*)fn_80049D54, /* whether it works on the other unit, and the effect */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80049558, /* the units take over the result */
    (void*)0x2012, (void*)fn_80049618, /* class change */
    0,
};
#pragma pop
#endif

void fn_80049E3C(void) {
    fn_801288D4(lbl_803CA870.unit);
    switch (lbl_803CA870.f18) {
    case 0:
        break;
    case 1:
        FLAGS(lbl_803CA870.unit) |= 0x08000000ULL;
        break;
    case 2:
        FLAGS(lbl_803CA870.unit) &= ~0x08000000ULL;
        FLAGS(lbl_803CA870.unit) &= ~0x100000000ULL;
        break;
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
/* Actions 61 to 63: the unit changes its form; f18 of the command state (0 to 2) tells them apart */
void* lbl_8037B168[] = {
    (void*)0x2003, (void*)"E_MetamorphoseSeq",
    (void*)0x200F, (void*)fn_80049E2C, /* the change on the map (E_MuTransform) */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80049E3C, /* the class of the new form and its flags */
    0,
};
#pragma pop
#endif

#define GIVE(name) fn_80110BB4(&it, fn_8010B228(name))

static inline u32 itemVal(Item* it, Unit* u) {
    return it->data ? fn_801107C0(it->data, u) : 0;
}

void fn_80049F8C(Act* q, void* proc) {
    Item it;
    u32 v;
    fn_80111B34(&it);
    switch (q->action) {
    case 0x50: GIVE("IID_JOG_AP"); break;
    case 0x51: GIVE("IID_JOG_AL"); break;
    case 0x52: GIVE("IID_JOG_AD"); break;
    case 0x5e: GIVE("IID_DHEGINHANSEA_AP"); break;
    case 0x5f: GIVE("IID_CEPHERAN_AL"); break;
    default:
        fn_80111C24(&it, -1);
        return;
    }
    fn_80027228(lbl_803C8E80, q->u1, &it);
    v = itemVal(&it, q->u1);
    *(u32*)(lbl_803C8E80 + 0x15e8) = v;
    *(u32*)(lbl_803C8E80 + 0x15ec) |= 0x20000;
    fn_80055DD8(proc);
    fn_80111C24(&it, -1);
}

void fn_8004A110(Act* q, void* proc) {
    Item it;
    fn_80111B34(&it);
    switch (q->action) {
    case 0x53: GIVE("IID_JOG_SP"); break;
    case 0x54: GIVE("IID_JOG_SL"); break;
    case 0x55: GIVE("IID_JOG_SD"); break;
    case 0x60: GIVE("IID_CEPHERAN_SL"); break;
    default:
        fn_80111C24(&it, -1);
        return;
    }
    fn_80026C44(lbl_803C8E80, q->u1, q->u2);
    fn_80026E64(lbl_803C8E80, &it);
    fn_8002B2AC(lbl_803C8E80, 0xf, 0);
    fn_8006C440(lbl_803C8E80);
    fn_8006DE18(lbl_803C8E80);
    fn_800262D8(lbl_803C8E80 + 0xde0);
    fn_80081194(lbl_8037AF80, proc);
    fn_80111C24(&it, -1);
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
/* Action 87 (IID_SPRT_HEAL): the two sides fn_8004564C hands to fn_800269E4, first the healer with the item, then the
   healed unit with the weapon it holds */
Spec lbl_8037B188 = {0, 0, 0, -1, 0, 0, 1};
Spec lbl_8037B198 = {0, 0, 0, 0, 1, 0, 1};
/* After action 87 (fn_800466B4) */
void* lbl_8037B1A8[] = {
    (void*)0x2003, (void*)"PostSprtHeal",
    (void*)0x2025, (void*)"E_TaikiToken",
    (void*)0x2012, (void*)fn_8009F958, /* events of kind 4 */
    (void*)0x2012, (void*)fn_8009FB28, /* events of kind 7 */
    (void*)0x2012, (void*)fn_8009F1A8, /* events of kind 2 */
    (void*)0x2012, (void*)fn_8009EEEC, /* events of kind 1 */
    (void*)0x2012, (void*)fn_800A1D40, /* game over */
    (void*)0x200F, (void*)fn_80053A7C, /* clears lbl_804CB56C */
    (void*)0x100A,
    0,
};
#pragma pop
#endif

void fn_8004A288(void) {
    fn_80126D9C(lbl_803CA870.unit, 0);
    fn_8011E414(lbl_803CA870.unit);
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
/* Action 88 (IID_SPRT_HEAL_SP): the same two sides */
Spec lbl_8037B1F0 = {0, 0, 0, -1, 0, 0, 1};
Spec lbl_8037B200 = {0, 0, 0, 0, 1, 0, 1};
/* After action 88 (fn_800466B4) */
void* lbl_8037B210[] = {
    (void*)0x2003, (void*)"PostSprtHealSp",
    (void*)0x200F, (void*)fn_8004A278, /* the healer falls */
    (void*)0x200F, (void*)fn_8004A288, /* its HP become zero and it is removed */
    (void*)0x2025, (void*)"E_TaikiToken",
    (void*)0x2012, (void*)fn_8009F958, /* events of kind 4 */
    (void*)0x2012, (void*)fn_8009FB28, /* events of kind 7 */
    (void*)0x2012, (void*)fn_8009F1A8, /* events of kind 2 */
    (void*)0x2012, (void*)fn_8009EEEC, /* events of kind 1 */
    (void*)0x2012, (void*)fn_800A1D40, /* game over */
    (void*)0x200F, (void*)fn_80053A7C, /* clears lbl_804CB56C */
    (void*)0x100A,
    0,
};
#pragma pop
#endif

void fn_8004A2C4(Act* q, void* proc) {
    Item it;
    fn_80111B34(&it);
    switch (q->action) {
    case 0x5b: GIVE("IID_JOG_SLNC"); break;
    case 0x5c: GIVE("IID_JOG_PRLYS"); break;
    case 0x5d: GIVE("IID_LEKAIN_SLNC"); break;
    default:
        fn_80111C24(&it, -1);
        return;
    }
    fn_80027228(lbl_803C8E80, q->u1, &it);
    *(u32*)(lbl_803C8E80 + 0x15e8) = itemVal(&it, q->u1);
    fn_8005627C(proc);
    fn_80111C24(&it, -1);
}
}
