/* The end of the map weather's file (801442E0-80146FF8; names guessed): the process that fades the weather, and the move
 * of the particles. Feeds only that link unit: the script is defined here. */
#include "game/rL_80133EB4/types.h"
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80369AF8) */

/* E_MapWeather (struct WeatherP of fn_80146BAC.cpp) */
struct Weather {
    u8 pad0[0x31];
    u8 kind;  /* 0x31: number of the weather, as for fn_80134624 */
    u8 pad32[2];
    u8 alpha; /* 0x34 */
    u8 pad35[0x54 - 0x35];
    Vec lo;   /* 0x54: the box new particles start in */
    Vec hi;   /* 0x60 */
};

/* E_WeatherAlpha */
struct WeatherFade {
    u8 pad0[0x30];
    int from; /* 0x30 */
    int to;   /* 0x34 */
    int time; /* 0x38: frames it takes */
    int t;    /* 0x3C */
};

extern "C" {

extern u8 lbl_80386540[];                           /* the script of E_MapWeather */
extern Weather* fn_80083B84(void* script);          /* find the process of a script */
extern void fn_80083B78(void* proc);                /* end its 0x201A command */
extern WeatherFade* fn_80081050(void* script, void* parent); /* start a process */
extern u8 fn_8001F04C(int from, int to, int total, int now);

void fn_80146EBC(WeatherFade* p) { p->t = 0; }

/* Every frame */
void fn_80146EC8(WeatherFade* p) {
    Weather* w;
    p->t++;
    if (p->t > p->time) {
        p->t = p->time;
        fn_80083B78(p);
    }
    w = fn_80083B84(lbl_80386540);
    w->alpha = fn_8001F04C(p->from, p->to, p->time, p->t);
}

extern void* lbl_803865F0[9];
#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* 0x2003 name, 0x1008 end another process of the script, 0x100A go on in the next frame, 0x200F call, 0x201A call every
 * frame until fn_80083B78, 0 end */
#pragma push
#pragma pool_strings off /* the name is an object of its own, in front of the pool of the functions */
void* lbl_803865F0[9] = {
    (void*)0x2003, (void*)"E_WeatherAlpha",
    (void*)0x1008,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80146EBC,
    (void*)0x201A, (void*)fn_80146EC8,
    0,
};
#pragma pop
#endif

/* Fades the weather from one alpha to another; without a time it is set at once. */
void fn_80146F40(Weather* w, int from, int to, int time) {
    if (time == 0) {
        w->alpha = to;
    } else {
        WeatherFade* p = fn_80081050(lbl_803865F0, w);
        p->from = from;
        p->to = to;
        p->time = time;
        w->alpha = from;
    }
}

/* Moves the box of the snow (7, 8, 9) and of the sparks (0x13) up or down. */
void fn_80146FBC(Weather* w, f32 d) {
    switch (w->kind) {
    case 7:
    case 8:
    case 9:
    case 0x13:
        w->lo.y += d;
        w->hi.y += d;
    }
}

} /* extern "C" */
