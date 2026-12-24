#include "game/rG_800A3D88/battle.h"
#include "game/rG_800A3D88/u_800AAD38.h"

#pragma auto_inline off

extern "C" {

extern u8 lbl_803CAB38[];

struct UnitH { u8 pad[0x3F0]; struct UnitD* m3f0; };
struct UnitD { u16 flags; };

UnitH* fn_8002C738(SceneGlobal*);
void fn_80186AF0(UnitD*, void*);
BOOL fn_800ACE88(void*);
int fn_800BD280(Chan*);
u8 fn_8024F7EC(const char*);
void fn_80252850(int, f32);
int fn_80251838(int, const char*, f32);
void fn_80252738(int, f32);
void fn_800C835C(int, u16);
void* fn_80081194(void*, void*);
void* fn_80083B84(void*);
void fn_80134DB0();
void fn_80062598(void*, void*);
void fn_8012D78C();
void fn_80062380(void*, void*);
void fn_80134E30();
void fn_80062454(void*);
void fn_801314E0();
void fn_8012D620();
void fn_8012D908();
void fn_80068AFC(int);
void fn_80068A6C(int);
void fn_80068AB4(int);
void fn_8002BCC4(SceneGlobal*);
UnitH* fn_8002C590(SceneGlobal*);
int fn_8011F428(UnitD*);
#if TARGET_PC
FE10_PROTO void fn_8010301C(void*, void*, int, int, p32arg);
#else
void fn_8010301C(void*, void*, int, int, int);
#endif
void fn_801868E8(UnitD*, void*);
void fn_8009E554(const char*, void*);
int fn_800A7C28(const char*);
int fn_800AE940(void*, int);

BOOL fn_800AE4FC(void* p) {
    return fn_800ACE88(p);
}

void fn_800AE4AC(void* p) {
    UnitH* u = fn_8002C738(&lbl_803C8E80);
    if (u != NULL) {
        UnitD* d = u->m3f0;
        if (d != NULL) {
            fn_80186AF0(d, p);
        }
    }
}

static inline Chan* ChGet(Battle* p, int i) {
    if (i < 0) {
        return NULL;
    }
    return p->ch[i];
}


void fn_800AE58C(Battle* p) {
    const char* s = lbl_803C8E80.m1600;
    if (s != NULL && *s != 0) {
        p->m7a = fn_8024F7EC(s);
        if ((s8)p->m7a == 3) {
            fn_80252850(3, 500.0f);
        } else {
            p->m7a = fn_80251838(3, s, 500.0f);
        }
    }
}

void fn_800AE61C(Battle* p) {
    int v = (s8)p->m7a;
    if (v >= 0) {
        fn_80252738(v, 1000.0f);
    }
}

void fn_800AE634(Battle* p) {
    fn_800C835C(3, p->m7c);
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_8038224C[];
#else
void fn_800ADC84(void*);
void fn_800ADC88(Battle*);
void fn_800ADCE8(Battle*);
void fn_800ADD08(void*);
void fn_800ADD0C(void*);
BOOL fn_800ADD10(Battle*);
void fn_800ADD38(void*);
void fn_800ADD3C(void*);
void fn_800ADD40(void*);
void fn_800ADD44(void*);
void fn_800ADD48(void*);
void fn_800ADD4C(void*);
void fn_800ADD50(void*);
BOOL fn_800ADD54(Battle*);
void fn_800ADDB8(Battle*);
void fn_800ADE54(void*);
void fn_800ADE58(Battle*);
BOOL fn_800ADECC(Battle*);
void fn_800ADF64(Battle*);
BOOL fn_800ADFA4(Battle*);
void fn_800AE03C(Battle*);
void fn_800AE0A8(Battle*);
void fn_800AE138(void*);
void fn_800AE13C(Battle*);
void fn_800AE230(Battle*);
void fn_800AE368(Battle*);
int fn_800AE500(Battle*);
#pragma push
#pragma pool_strings off /* the name of a process is an object of its own */
/* Script of the battle scene (Battle in battle.h). The fight comes from an event queue (m88) as a list of turns: one side
 * attacks, the other one defends. Command words: rJ_800799AC/NOTES.md, "Script format"; the functions go to labels, too
 * (fn_80083DC4). */
void* lbl_8038224C[125] = {
    (void*)0x2003, (void*)"E_BMainSeq2",
    (void*)0x22102, (void*)266,        /* screen fade in, in milliseconds */
    (void*)0x2004, (void*)fn_800ADD08, /* when it ends: ends all processes of the scene */
    (void*)0x200F, (void*)fn_800ADC84, /* sets the scene up */
    (void*)0x200F, (void*)fn_800AE58C, /* the music, if this battle has its own */
    (void*)0x2005, (void*)fn_800ADCE8, /* every frame: goes to 12 when the fight takes longer than three minutes */
    (void*)0x200F, (void*)fn_800ADC88, /* goes to 1, 0 or 2 */

    (void*)0x11001,                    /* 1: both take their stance or pose */
    (void*)0x200F, (void*)fn_800ADD0C,
    (void*)0x2014, (void*)fn_800ADD10, /* until the wait (m7e) is over */
    (void*)0x2014, (void*)fn_800AE4FC, /* until the motions of both are over */
    (void*)0x3100C,

    (void*)0x31001,                    /* 3: the skills that begin before the first turn */
    (void*)0x1110,                     /* until all files are read */
    (void*)0x200F, (void*)fn_800ADF64,
    (void*)0x2015, (void*)fn_800ADFA4, /* one skill per frame */
    (void*)0x4100C,

    (void*)0x21001,                    /* 2: first one of them poses, then the other one */
    (void*)0x200F, (void*)fn_800ADD4C,
    (void*)0x2014, (void*)fn_800AE4FC,
    (void*)0x200F, (void*)fn_800ADD4C,
    (void*)0x2014, (void*)fn_800AE4FC,
    (void*)0x3100C,

    (void*)0x1001,                     /* 0: the attacker runs at the opponent */
    (void*)0x200F, (void*)fn_800ADD48,
    (void*)0x2014, (void*)fn_800AE4FC,
    (void*)0x200F, (void*)fn_800ADD38,
    (void*)0x5100C,

    (void*)0x41001,                    /* 4: from one turn to the next */
    (void*)0x2014, (void*)fn_800AE500, /* until the HP bars stand still */
    (void*)0x2014, (void*)fn_800AE4FC,
    (void*)0x2014, (void*)fn_800ADD10,
    (void*)0x200F, (void*)fn_800ADD38, /* the next turn; goes to 7 if there is none */
    (void*)0x1110,
    (void*)0x5100C,

    (void*)0x51001,                    /* 5: a turn */
    (void*)0x200F, (void*)fn_800ADD3C, /* reads its events */
    (void*)0x200F, (void*)fn_800ADD44, /* chooses the motions of both */
    (void*)0x200F, (void*)fn_800ADD50, /* the attacker runs, if the opponent is far away */
    (void*)0x2015, (void*)fn_800ADD54, /* until it is there */
    (void*)0x200F, (void*)fn_800ADF64, /* the skills of the turn */
    (void*)0x2015, (void*)fn_800ADFA4,
    (void*)0x200F, (void*)fn_800ADDB8, /* the attack; goes to 4 if there is no motion for it */
    (void*)0x2014, (void*)fn_800ADE54, /* its hits; goes to 9 if the opponent strikes back at once */
    (void*)0x200F, (void*)fn_800ADD40, /* goes to 4, 5 or 12 */

    (void*)0x91001,                    /* 9: the opponent strikes back (the skill Counter) */
    (void*)0x200F, (void*)fn_800ADE58,
    (void*)0x2014, (void*)fn_800ADD10,
    (void*)0x2014, (void*)fn_800ADECC,
    (void*)0x200F, (void*)fn_800ADD40,

    (void*)0x61001,                    /* 6: nothing goes here */
    (void*)0x2014, (void*)fn_800AE4FC,
    (void*)0x5100C,

    (void*)0xD1001,                    /* 13: nothing goes here */
    (void*)0x100B,

    (void*)0x71001,                    /* 7: the fight is over */
    (void*)0x2014, (void*)fn_800AE500,
    (void*)0x200F, (void*)fn_800AE03C, /* goes to 8 if one of them has lost all hit points */
    (void*)0xB100C,

    (void*)0x81001,                    /* 8: its death */
    (void*)0x200F, (void*)fn_800AE0A8,
    (void*)0x2014, (void*)fn_800AE138,
    (void*)0x200F, (void*)fn_800AE13C, /* goes to 10 if the player's unit has won, else to 12 */
    (void*)0xC100C,

    (void*)0xA1001,                    /* 10: the victory pose */
    (void*)0x200F, (void*)fn_800AE230,
    (void*)0xB100C,

    (void*)0xB1001,                    /* 11: what the player's unit gets */
    (void*)0x200F, (void*)fn_800AE368, /* experience and growth */
    (void*)0x200F, (void*)fn_800AE4AC, /* effect of a class change */
    (void*)0x2014, (void*)fn_800ADD10,
    (void*)0xC100C,

    (void*)0xC1001,                    /* 12: the end */
    (void*)0x200F, (void*)fn_800AE634, /* screen fade out, m7c milliseconds */
    (void*)0x1104,                     /* until it is over */
    (void*)0x200F, (void*)fn_800AE61C, /* the music fades out */
    0,
};
#pragma pop
#endif

void* fn_800AE644(void* parent) {
    return fn_80081194(lbl_8038224C, parent);
}

BOOL fn_800AE654() {
    return fn_80083B84(lbl_8038224C) != NULL;
}

void fn_800AE688(void* p) {
    fn_80134DB0();
    fn_80062598(lbl_803CAB38, p);
    fn_8012D78C();
}

void fn_800AE6C8() {
    fn_80062380(lbl_803CAB38, lbl_803CAB38 + 0x914);
    fn_80134E30();
    fn_80062454(lbl_803CAB38);
    fn_801314E0();
    fn_8012D620();
    fn_8012D908();
}

void fn_800AE714() {
    fn_80068AFC(1000);
    if (lbl_803C8E80.m1600 != NULL) {
        fn_80068A6C(1000);
    }
}

void fn_800AE754() {
    if (lbl_803C8E80.m1600 != NULL) {
        fn_80068AB4(1000);
    }
}


void fn_800AE88C(void* p) {
    if (lbl_803C8E80.flags & 0x00200000) {
        fn_8009E554("LastBattlePreMovie", p);
    }
}

void fn_800AE8B8(void* p) {
    if (lbl_803C8E80.flags & 0x00200000) {
        fn_8009E554("LastBattlePostMovie", p);
    }
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80382440[];
#else
void fn_800448C8(void);
void fn_80044910(void);
void fn_800AE774(void*);
#pragma push
#pragma pool_strings off
/* Script that leaves the map for the battle scene and comes back; fn_80044E88 starts it. */
void* lbl_80382440[39] = {
    (void*)0x2003, (void*)"E_BMapBattle",
    (void*)0x200F, (void*)fn_800AE714, /* the sounds of the map fade out, its music if the battle has its own */
    (void*)0x32102, (void*)266,        /* screen fade out, in milliseconds */
    (void*)0x1104,                     /* until it is over */
    (void*)0x200F, (void*)fn_800AE688, /* frees the map */
    (void*)0x100A,
    (void*)0x110F,                     /* until the last frame is drawn */
    (void*)0x200F, (void*)fn_800AE88C, /* event script before the last battle of the game */
    (void*)0x200F, (void*)fn_80044910, /* closes the heap BMAP_FILE */
    (void*)0x3105, (void*)"BATTLE", (void*)-1, /* opens a heap with all the memory that is free */
    (void*)0x200F, (void*)fn_800AE644, /* the battle scene; this script goes on when it has ended */
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x200F, (void*)fn_800AE8B8, /* event script after the last battle of the game */
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x1106,                     /* closes the heap BATTLE */
    (void*)0x200F, (void*)fn_800448C8, /* opens the heap BMAP_FILE */
    (void*)0x200F, (void*)fn_800AE774, /* what the battle has changed in the units, class change */
    (void*)0x200F, (void*)fn_800AE754, /* the music of the map */
    (void*)0x200F, (void*)fn_800AE6C8, /* loads the map */
    (void*)0x22102, (void*)266,        /* screen fade in */
    (void*)0x1104,
    0,
};
#pragma pop
#endif

void* fn_800AE8E4(void* parent) {
    return fn_80081194(lbl_80382440, parent);
}

int fn_800AE8F4(void* p, const char* name) {
    if (name == NULL) {
        return 0;
    }
    return fn_800AE940(p, fn_800A7C28(name));
}

} // extern "C"
