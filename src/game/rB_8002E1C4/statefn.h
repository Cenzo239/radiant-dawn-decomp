#ifndef RB_STATEFN_H
#define RB_STATEFN_H
#include "game/rB_8002E1C4/types.h"
#include "game/rB_8002E1C4/statefn_str.h"

/* Map-action range setup (0x8003CA20..0x8003DCAC): highlight the range,
 * then start a menu/state object with fn_800D042C. Each object is a C++
 * local static of a class derived from a base with a vtable at +4: the
 * inlined constructors store the base vtable (a dead store) and then the
 * real one. Writing both stores is what gives the original register
 * choice. lbl_StateBaseVt never appears in the output.
 *
 * The objects, their guards and the class tables are defined in address
 * order in fn_8004288C.cpp (and statefn_bss.h): the original keeps them
 * together, whatever function uses them. */

#ifdef __cplusplus
extern "C" { /* C files that include this header are also merged into a C++ source */
#endif
typedef struct MapUnit MapUnit;
typedef struct RangeState {
    MapUnit* unit;
    u32 x4;
    u8 pad8[6];
    s8 xe;
    u8 padf[0x13 - 0xf];
    u8 x13;
    u8 x14;
    u8 pad15[2];
    u8 x17;
    u8 pad[0x130 - 0x18];
} RangeState;
/* Every file that includes this header declares `extern RangeState lbl_803CA870;` itself: the
 * merged unit 0x8003CD54..0x80042AC4 also includes rT_80026898/types.h, where the same object is
 * a CmdState, and two declarations at global scope clash. */
void* fn_800D042C(void* a, void* b);
void** fn_80044FD0(RangeState* s);

typedef struct Sprite {
    u8 pad[8];
    s16 x8;
    u8 pada[0x18 - 0xa];
    u32 flags;
} Sprite;
typedef struct Effect {
    u8 pad[0x30];
    Sprite* x30;
} Effect;
Effect* fn_800E3C04(const char* name, void* p);
void fn_800E4AD4(Effect* e, f32 v);

/* Class tables: two zero words (no RTTI), then the virtual functions; a slot is named after its
 * offset. All virtual functions of these classes are inline in the original, so the tables are weak
 * and the code reaches them by name, never through the section base. */
typedef void (*StateFn)(void);

/* What a range does while the player picks a target in it: class Menu of rK_800CF8BC/types.h, called
 * by the process "E_KouhoSelector" (fn_800D025C). */
typedef struct RangeStateVt {
    void* rtti;
    int offset;
    StateFn v08; /* place and opacity of the window, from the frames the target is under the cursor */
    StateFn v0C; /* the choice starts: show the tiles of the range */
    StateFn v10; /* the choice ends */
    StateFn v14; /* A button: takes the target; returns flags (1 end, 4 play the sound of v30, ...) */
    StateFn v18; /* B button: returns flags */
    StateFn v1C; /* the cursor has moved to another tile */
    StateFn v20; /* empty in every class */
    StateFn v24; /* move the cursor */
    StateFn v28; /* draw the cursor */
    StateFn v2C; /* draw the window about the target */
    StateFn v30; /* name of the sound of the A button */
} RangeStateVt;

/* Ranges of an attack: the class adds one virtual function */
typedef struct RangeAttackVt {
    RangeStateVt state;
    StateFn v34; /* the item of the attack */
} RangeAttackVt;

/* Filter that marks the targets of a range (class RangeFunctor in fn_800399B0.cpp ..) */
typedef struct RangeFilterVt {
    void* rtti;
    int offset;
    StateFn visitUnit; /* v08: (filter, unit) */
    StateFn visitTile; /* v0C: (filter, x, y) */
} RangeFilterVt;

typedef struct StateObj {
    u32 x0;
    void* desc;
} StateObj;
typedef struct MidStateObj {
    u32 x0;
    void* desc;
    Effect* x8;
} MidStateObj;
typedef struct BigStateObj {
    u32 x0;
    void* desc;
    int x8;
    Effect* xc;
} BigStateObj;
typedef struct AttackStateObj {
    u32 x0;
    void* desc;     /* a RangeAttackVt */
    Effect* x8[2];  /* EID_2TIMES of both sides */
    Effect* x10[2]; /* EID_4TIMES */
} AttackStateObj;
typedef struct HealStateObj {
    u32 x0;
    void* desc;
    int x8;
    Effect* xc;
    Effect* x10;
    u8 pad[4];
} HealStateObj;

extern u8 lbl_StateBaseVt[];
#ifdef __cplusplus
}
#endif
#define CTOR(o, d) ((o)->desc = lbl_StateBaseVt, (o)->desc = &(d))

#define INIT_CG(guard, obj, dsc) do { CTOR(&obj, dsc); guard = 1; } while (0)
#define INIT_GC(guard, obj, dsc) do { guard = 1; CTOR(&obj, dsc); } while (0)

#define TARGET (*fn_80044FD0(&lbl_803CA870))

/* plain: obj = {x0, desc}. MID_FN/BIG_FN take one of statefn_bss.h's objects. */
#define STATE_FN(name, INIT, guard, obj, dsc, call) \
    extern s8 guard; \
    extern StateObj obj; \
    extern RangeStateVt dsc; \
    void name(void* a) \
    { \
        call; \
        if (!guard) INIT(guard, obj, dsc); \
        fn_800D042C(&obj, a); \
    }

/* with an arrow effect at +8 */
#define MID_FN(name, INIT, guard, obj, dsc, call) \
    extern s8 guard; \
    extern RangeStateVt dsc; \
    void name(void* a) \
    { \
        call; \
        if (!guard) INIT(guard, obj, dsc); \
        obj.x8 = fn_800E3C04("EID_ARROW4", fn_800D042C(&obj, a)); \
        obj.x8->x30->flags |= 4; \
        fn_800E4AD4(obj.x8, 0.03f); \
        obj.x8->x30->x8 = 0x14; \
    }

/* with a value at +8 and an arrow effect at +0xC */
#define BIG_FN(name, INIT, guard, obj, dsc, call, setval) \
    extern s8 guard; \
    extern RangeStateVt dsc; \
    void name(void* a) \
    { \
        call; \
        if (!guard) INIT(guard, obj, dsc); \
        setval; \
        obj.xc = fn_800E3C04("EID_ARROW4", fn_800D042C(&obj, a)); \
        obj.xc->x30->flags |= 4; \
        fn_800E4AD4(obj.xc, 0.03f); \
        obj.xc->x30->x8 = 0x14; \
    }

#endif
