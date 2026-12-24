/* Two processes that work on the map model (the whole original file, 8013BC74-8013C20C; names guessed).
 * E_MapRoofProc: while it lives the battle map has the tile data the map would have without its doors; the AI starts it
 * around a path search (fn_801719A4). E_MapQuake: shakes the map camera, `count` times `period` frames. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

/* The map camera (unit 8012F070); only the call the quake needs. */
class QuakeCamera {
public:
    u8 pad0[0x6C];
    virtual void SetShake(Vec* offset);
};

struct QuakeProc {
    u8 pad0[0x30];
    int count;        /* 0x30: shakes left; with 0 or less it goes on until it is killed */
    int angle;        /* 0x34: direction of the shake, degrees */
    int period;       /* 0x38: frames of one shake */
    int t;            /* 0x3C: frame of the shake */
    f32 amp;          /* 0x40 */
    QuakeCamera* cam; /* 0x44 */
};

extern "C" {

extern MapModel* fn_8013B9A8(void);      /* the map model */
extern void fn_801379F8(MapModel*, int); /* rebuild the tile data from the map model */
extern int fn_801CA1E8(Mesh*);           /* group flags 0x800 (door) or 0x1000 */
extern int fn_801CA218(Mesh*);           /* group flag 0x1000 */
extern int fn_801CA228(Mesh*);           /* group flag 0x100000 */
extern int fn_801CA260(Mesh*);           /* visible: neither hidden (4) nor left out (8) */
extern QuakeCamera* fn_8012FCD0(void);   /* the map camera */
extern u32 fn_80089ED0(void);            /* random number */
extern f32 fn_8001EF30(f32 from, f32 to, f32 total, f32 now);
extern f64 fn_80295940(f32); /* sin */
extern void fn_803134A8(f32, Vec*, Vec*);       /* PSVECScale */
extern void fn_80312654(void*, int axis, f32);  /* PSMTXRotRad */
extern void fn_80312DB4(void*, Vec*, Vec*);     /* PSMTXMultVec */
extern void fn_80312444(void*, void*);          /* PSMTXTranspose */
extern void* fn_8000FB88(void);                 /* view matrix */
#if TARGET_PC
extern FE10_PROTO void* fn_80081050(void* script, p32arg parent);
#else
extern void* fn_80081050(void* script, int parent); /* start a process */
#endif
extern void* fn_80083B84(void* script); /* find a process */
extern void fn_800846BC(void* script);  /* end the processes of a script */
extern void fn_80083B78(void* proc);    /* end this process */

/* Recomputes the tile data without the visible doors, with `all` also without the 0x1000 meshes. */
void fn_8013BC74(void* proc, int all) {
    Mesh* list[66];
    MapModel* mm = fn_8013B9A8();
    if (mm) {
        int n = 0;
        int i;
        for (i = 0; i < mm->nMesh; i++) {
            Mesh* m = MeshAt(mm, i);
            if (fn_801CA1E8(m) && fn_801CA228(m) == 0 && (all || fn_801CA218(m) == 0) && fn_801CA260(m)) {
                list[n++] = m;
                m->flags |= 8;
            }
        }
        fn_801379F8(mm, 0);
        for (i = 0; i < n; i++) list[i]->flags &= ~8;
    }
}

/* End callback: the tile data as it is. */
void fn_8013BE60(void) {
    MapModel* mm = fn_8013B9A8();
    if (mm) fn_801379F8(mm, 0);
}

/* Process script words: 0x2003 name, 0x1008 only one process of the script at a time, 0x2004 end callback,
 * 0x200F call, 0x201A call every frame, 0x100A wait a frame, 0x100B wait for the end, 0 end. */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
void* lbl_80386158[7] = {
    (void*)0x2003, (void*)"E_MapRoofProc",
    (void*)0x1008,
    (void*)0x2004, (void*)fn_8013BE60,
    (void*)0x100B,
    0
};
#pragma pop
#else
extern void* lbl_80386158[7];
#endif

void fn_8013BE90(int all, int parent) {
    if (parent == 0) parent = 3;
    fn_8013BC74(fn_80081050(lbl_80386158, parent), all);
}

void fn_8013BED8(void) { fn_800846BC(lbl_80386158); }

void fn_8013BEE4(QuakeProc* p) {
    u8 rot[0x30];
    u8 view[0x30];
    Vec v = {0.0025f, 0.00125f, 0.0005f};
    p->t++;
    f32 s = fn_80295940(fn_8001EF30(0.0f, 6.2831855f, p->period, p->t));
    fn_803134A8(s * p->amp, &v, &v);
    fn_80312654(rot, 'z', 0.017453292f * p->angle);
    fn_80312DB4(rot, &v, &v);
    fn_80312444(fn_8000FB88(), view);
    fn_80312DB4(view, &v, &v);
    {
        Vec offset = v;
        p->cam->SetShake(&offset);
    }
    if (p->t >= p->period) {
        p->t = 0;
        if (p->count > 0) p->count--;
        if (p->count == 0) {
            fn_80083B78(p);
        } else {
            p->angle = fn_80089ED0() % 360;
        }
    }
}

void fn_8013C094(QuakeProc* p) {
    p->t = 0;
    p->cam = fn_8012FCD0();
    p->angle = fn_80089ED0() % 360;
}

void fn_8013C0F8(QuakeProc* p) {
    Vec zero = {0.0f, 0.0f, 0.0f};
    Vec copy = {0.0f, 0.0f, 0.0f};
    QuakeCamera* cam = p->cam;
    cam->SetShake(&zero);
}

void fn_8013C148(QuakeProc* p) { fn_8013BEE4(p); }

#if !TARGET_PC
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
void* lbl_80386174[11] = {
    (void*)0x2003, (void*)"E_MapQuake",
    (void*)0x1008,
    (void*)0x100A,
    (void*)0x2004, (void*)fn_8013C0F8,
    (void*)0x200F, (void*)fn_8013C094,
    (void*)0x201A, (void*)fn_8013C148,
    0
};
#pragma pop
#else
extern void* lbl_80386174[11];
#endif

/* Starts a quake. One with a number of shakes does not replace the quake that is running. */
void fn_8013C14C(
#if TARGET_PC
f32 amp, int period, int count, void* parent
#else
f32 amp, int period, int count, int parent
#endif
) {
    if (amp != 0.0f && period != 0 && count != 0 && fn_8012FCD0() != 0 &&
        (count <= 0 || fn_80083B84(lbl_80386174) == 0)) {
        QuakeProc* p = (QuakeProc*)fn_80081050(lbl_80386174, parent);
        p->period = period;
        p->amp = amp;
        p->count = count;
    }
}

void fn_8013C200(void) { fn_800846BC(lbl_80386174); }

} /* extern "C" */
