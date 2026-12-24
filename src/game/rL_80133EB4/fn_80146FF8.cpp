/* The banner of a new phase (the whole original file, 80146FF8-801475F4; names guessed). fn_8014753C starts it for the
 * army whose turn begins. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80369B30) */

struct PhaseProc;

/* A model or effect process started by name (struct ModelProc of rK_800CF8BC/fn_800E1E00.cpp). */
struct Effect;
struct EffectData {
    u8 pad0[0xA0];
    void (*onEnd)(Effect*); /* 0xA0 */
    PhaseProc* owner;       /* 0xA4: the first of the values that fn_800E4904 sets for the callbacks */
};
struct Effect {
    u8 pad0[0x30];
    EffectData* d; /* 0x30 */
};

/* E_PhaseChange. The position and the alpha are those of a banner of its own; nothing here draws one now, the effect
 * does. */
struct PhaseProc {
    u8 pad0[0x30];
    int t;          /* 0x30 */
    int alpha;      /* 0x34 */
    f32 x;          /* 0x38: comes in from the left and leaves to the right */
    f32 y;          /* 0x3C */
    int x40;
    int time;       /* 0x44: frames it takes to come in, and to leave */
    int wait;       /* 0x48: frames between the two */
    Effect* effect; /* 0x4C */
};

struct Unit {
    u8 pad0[0xE8];
    Unit* next; /* 0xE8 */
    u8 padEC[0x10C - 0xEC];
    u32 flags;  /* 0x10C: a unit with 4 does not count here */
};

/* The units of an army. */
struct Army {
    Unit* first;
    Unit* last;
    u32 x8;
};

/* The state of the options that fn_80060728 returns. */
struct Options {
    u32 pad0 : 30;
    u32 kind : 2;
    u32 rumble : 1; /* 0x4 */
};

/* What plays on a sound channel. */
class Sound {
public:
    virtual int v08();
    virtual int v0C();
    virtual int v10(); /* is it playing? */
};

extern "C" {

extern u8 lbl_803CAB38[];  /* the state of the map; 0x11 = the army whose turn it is */
extern Army* lbl_804CB814; /* player, enemy, other, partner */

extern void* fn_8006074C(void*);                      /* the data of the chapter */
extern Options* fn_80060728(void*);
extern int fn_80068424(void* chapter, u8 army);       /* name of the music of the army's phase, 0 = none */
extern void fn_80043DE8(int ms);                      /* stops that music, if it plays, fading it out */
extern void fn_80053A7C(void);
extern s8 fn_8024F7EC(const char* music);             /* the channel it plays on, -1 = none */
extern Sound* fn_8024F3FC(int channel);
#if TARGET_PC
extern FE10_PROTO void fn_80251838(int, p32arg, float);
#else
extern void fn_80251838(f32 ms, int channel, int music); /* play music; ms = time of the fade */
#endif
extern void fn_800E24F8(const char* name);            /* read the files of an effect */
extern int fn_800E272C(const char* name);             /* are they there? */
extern Effect* fn_800E3810(const char* name, void* parent);
extern void fn_800E4904(Effect*, int i, void* value); /* a value for its callbacks */
extern void fn_800E4B20(Effect*, int frame);
extern int fn_800E44CC(void);                         /* is an effect still running? */
extern void fn_80280EA4(void);                        /* sends the process of lbl_80392A68 to its label 3 */
extern f32 fn_8001EBC8(f32 from, f32 to, f32 total, f32 now, int curve);
extern f32 fn_8001EF30(f32 from, f32 to, f32 total, f32 now);
extern void* fn_80081050(void* script, void* parent); /* start a process */
extern void* fn_80081194(void* script, void* parent);
extern void fn_80083B78(void* proc);                  /* end its 0x201A command */

extern void* lbl_80386618[22];
extern void* lbl_80386670[9];

static inline const char* BannerName(void) {
    switch (lbl_803CAB38[0x11]) {
    case 0: return "EID_PHASEPLAYER";
    case 1: return "EID_PHASEENEMY";
    case 2: return "EID_PHASEOTHER";
    case 3: return "EID_PHASEPARTNER";
    }
    return 0;
}

/* Stops the music of the phase if it still plays, and asks for the files of the banner. */
void fn_80146FF8(void) {
    fn_80043DE8(250);
    fn_80053A7C();
    fn_800E24F8(BannerName());
}

/* Until they are there. */
void fn_80147098(void* p) {
    if (fn_800E272C(BannerName())) fn_80083B78(p);
}

/* End callback of the banner. */
void fn_80147148(Effect* e) { e->d->owner->effect = 0; }

/* Starts the banner, and the music of the army on a free channel unless the map is already won. */
void fn_8014715C(PhaseProc* p) {
    void* chapter = fn_8006074C(lbl_803CAB38);
    p->t = 0;
    p->alpha = 0;
    p->x = 0.0f;
    p->y = 0.0f;
    p->time = 15;
    p->wait = 30;
    if (fn_8024F7EC("BGM_MAP_WIN1") == -1) {
        int music = fn_80068424(chapter, lbl_803CAB38[0x11]);
        if (music) {
            int i;
            for (i = 1; i < 4; i++) {
                Sound* s = fn_8024F3FC((s8)i);
                if (s == 0 || s->v10() == 0) {
                    fn_80251838(0.0f, (s8)i, music);
                    break;
                }
            }
        }
    }
    p->effect = fn_800E3810(BannerName(), p);
    if (p->effect) {
        fn_800E4904(p->effect, 0, p);
        p->effect->d->onEnd = fn_80147148;
    }
}

/* It comes in. */
void fn_801472F8(PhaseProc* p) {
    p->t++;
    p->x = fn_8001EBC8(-256.0f, 0.0f, p->time, p->t, 2);
    p->alpha = fn_8001EF30(0.0f, 255.0f, p->time, p->t);
    if (p->t >= p->time) fn_80083B78(p);
}

/* It stays; a button ends it early. */
void fn_801473D4(PhaseProc* p) {
    p->wait -= 1;
    if (p->wait == 0) {
        fn_80083B78(p);
    } else if (lbl_804CB5B8->v48() & 0x400) {
        if (p->effect) fn_800E4B20(p->effect, 0x14);
        fn_80083B78(p);
    }
}

/* It leaves. */
void fn_8014744C(PhaseProc* p) {
    p->t--;
    p->x = fn_8001EBC8(256.0f, 0.0f, p->time, p->t, 2);
    p->alpha = fn_8001EF30(0.0f, 255.0f, p->time, p->t);
    if (p->t <= 0) fn_80083B78(p);
}

/* The controller rumbles for 10 frames. */
void fn_80147524(void) { lbl_804CB5B8->vA8(10); }

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* Script words: 0x2003 name, 0x200F call, 0x1110 wait for the file reads, 0x201A call every frame until fn_80083B78,
 * 0x100A sleep (upper half = frames), 0x2014 wait while the call returns nonzero, 0 end. */
#pragma push
#pragma pool_strings off /* the name is an object of its own, in front of the pool of the functions */
void* lbl_80386618[22] = {
    (void*)0x2003, (void*)"E_PhaseChange",
    (void*)0x200F, (void*)fn_80280EA4,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_80146FF8,
    (void*)0x201A, (void*)fn_80147098,
    (void*)0x2100A,
    (void*)0x200F, (void*)fn_8014715C,
    (void*)0x201A, (void*)fn_801472F8,
    (void*)0x201A, (void*)fn_801473D4,
    (void*)0x201A, (void*)fn_8014744C,
    (void*)0xA100A,
    (void*)0x2014, (void*)fn_800E44CC,
    0,
};
#pragma pop

/* Three short rumbles, one every 20 frames */
void* lbl_80386670[9] = {
    (void*)0x200F, (void*)fn_80147524,
    (void*)0x14100A,
    (void*)0x200F, (void*)fn_80147524,
    (void*)0x14100A,
    (void*)0x200F, (void*)fn_80147524,
    0,
};
#endif

/* Announces the phase, unless the army has no unit that counts. */
void fn_8014753C(void* parent) {
    Unit* u = lbl_804CB814[lbl_803CAB38[0x11]].first;
    while (u) {
        u32 f = u->flags;
        u = u->next;
        if (!(f & 4)) goto found;
    }
    return;
found:
    fn_80081194(lbl_80386618, parent);
    if (fn_80060728(lbl_803CAB38)->kind == 2 && fn_80060728(lbl_803CAB38)->rumble) {
        fn_80081050(lbl_80386670, parent);
    }
}

} /* extern "C" */
