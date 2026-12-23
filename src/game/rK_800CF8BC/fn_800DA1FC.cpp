/* Script command: turn a unit to face the tile (x, y) over dur milliseconds
   (negative: default speed). Proposed name: ScrUnitTurnToPos. */
#include "game/rK_800CF8BC/types.h"

struct OptProc {
    u8 pad0[0x45];
    u8 b45;
};
struct Unit {
    u16 h0;
    u8 pad2[0xEC - 2];
    void* person;
    u8 padF0[0x3F0 - 0xF0];
};

extern Unit* lbl_804CB810;
extern u32 lbl_804CB700;
extern u8 lbl_80384018[];
extern u8 lbl_80384030[];

extern "C" {
OptProc* fn_80083B84(u8*);
OptProc* fn_80081050(u8*, void*);
void* fn_8009E898();
void* fn_800A237C();
int fn_8011F5B4(Unit*);
f32 fn_800FB100(Unit*, f32, f32);
int fn_800FC09C(Unit*, f32);
void fn_80102E10(Unit*, int, u8, void*, f32);

static inline void* Parent30() {
    void* q = fn_800A237C();
    if (q == 0) {
        q = fn_8009E898();
    }
    return q;
}

static inline OptProc* Get30() {
    OptProc* p = fn_80083B84(lbl_80384030);
    if (p) {
        return p;
    }
    return fn_80081050(lbl_80384030, Parent30());
}

static inline BOOL TurnSnap(Unit* u) {
    OptProc* p = fn_80083B84(lbl_80384018);
    if (p && p->b45 == 0) {
        return 0;
    }
    return (u->h0 & 0xC000) == 0;
}

static inline int TurnFrames(Unit* u, int angle, int dur) {
    if (dur < 0) {
        return fn_800FC09C(u, angle);
    }
    return dur / 16.666666f;
}

/* flags and frames are declared first: declaration order sets the register rank. */
int fn_800DA1FC(int id, int x, int y, int dur) {
    int flags;
    int frames;
    Unit* u;
    int angle;
    id = (u8)id;
    if (id) {
        u = &lbl_804CB810[id - 1];
    } else {
        u = 0;
    }
    if (u == 0 || u->person == 0) {
        return 0;
    }
    if (fn_8011F5B4(u) == 0) {
        return 0;
    }
    angle = fn_800FB100(u, 0.5f + x, 0.5f + y);
    if (dur < 0) {
        frames = fn_800FC09C(u, angle);
    } else {
        frames = dur / 16.666666f;
    }
    flags = 0;
    if (TurnSnap(u)) {
        flags |= 1;
    }
    if ((lbl_804CB700 & 0x8001) || frames == 0) {
        fn_80102E10(u, 0, flags, 0, angle);
    } else {
        fn_80102E10(u, frames, flags, Get30(), angle);
    }
    return 1;
}
}
