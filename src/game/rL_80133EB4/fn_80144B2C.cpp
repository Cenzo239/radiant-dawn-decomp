/* Callbacks of the weather processes (names guessed): the ends of E_MapSandStorm, E_MapSnow and E_KanekoRain, and what
 * E_MapWave does every frame. */
#include "game/rL_80133EB4/types.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

/* What plays on a sound channel. */
struct Sound {
    virtual void v08();
    virtual void v0C();
    virtual int v10(); /* is it playing? */
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(int); /* (ms) stop, fading out */
};

/* The particles of the snow (class WeatherParticles of fn_8014531C.cpp). */
struct Particles {
    void* items;
    void* stack;
};

struct SandStorm {
    u8 pad0[0x31];
    s8 sound;  /* 0x31: -1 = none */
    u8 pad32[0x50 - 0x32];
    void* tpl; /* 0x50 */
};
struct Snow {
    u8 pad0[0x31];
    s8 sound;             /* 0x31 */
    u8 pad32[6];
    void* tpl;            /* 0x38 */
    Particles* particles; /* 0x3C */
};
struct Rain {
    u8 pad0[0x38];
    s8 sound;     /* 0x38 */
    u8 pad39[3];
    void* tpl;    /* 0x3C */
    void* marks;  /* 0x40: on the ground */
    void* lines;  /* 0x44: vertices of the streaks */
    void* groups; /* 0x48: of streaks */
};

/* A model or effect process started by name (struct ModelProc of rK_800CF8BC/fn_800E1E00.cpp). */
struct EffectData {
    u8 pad0[0x18];
    u32 flags; /* 0x18: 0x10 hidden */
};
struct Effect {
    u8 pad0[0x30];
    EffectData* d; /* 0x30 */
};
struct Wave {
    u8 pad0[0x30];
    Effect* effect; /* 0x30: EID_AIR_WAVE_2D */
};

/* E_MapWeather (struct WeatherP of fn_80146BAC.cpp) */
struct Weather {
    u8 pad0[0x30];
    u8 visible; /* 0x30 */
};

extern "C" {

extern u8 lbl_80386540[];                    /* the script of E_MapWeather */
extern Weather* fn_80083B84(void* script);   /* find the process of a script */
extern void fn_80078E24(void*);              /* free */
extern void fn_80079474(void*);              /* free a buffer of fn_800791B0 */
extern void fn_8001D424(void* tpl);          /* free a texture file */
extern Sound* fn_8024F484(s8 channel);

void fn_80144B2C(SandStorm* p) {
    fn_8001D424(p->tpl);
    if (p->sound >= 0) {
        Sound* s = fn_8024F484(p->sound);
        if (s && s->v10()) s->v24(0);
    }
}

void fn_801458B4(Snow* p) {
    Sound* s;
    Particles* l = p->particles;
    if (l) {
        if (l) { /* delete */
            fn_80078E24(l->items);
            l->items = 0;
            fn_80078E24(l->stack);
            l->stack = 0;
            fn_80078E24(l);
        }
        p->particles = 0;
    }
    fn_8001D424(p->tpl);
    if (p->sound >= 0) {
        s = fn_8024F484(p->sound);
        if (s && s->v10()) s->v24(0);
    }
}

void fn_80146928(Rain* p) {
    fn_80079474(p->groups);
    fn_80079474(p->lines);
    fn_80079474(p->marks);
    fn_8001D424(p->tpl);
    if (p->sound >= 0) {
        Sound* s = fn_8024F484(p->sound);
        if (s && s->v10()) s->v24(0);
    }
}

/* The heat haze is hidden with the weather. */
void fn_801469D4(Wave* p) {
    Weather* w = fn_80083B84(lbl_80386540);
    Effect* e = p->effect;
    if (e) {
        if (w->visible) {
            e->d->flags &= ~0x10;
        } else {
            e->d->flags |= 0x10;
        }
    }
}

} /* extern "C" */
