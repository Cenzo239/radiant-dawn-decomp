/* Events that change the map model: doors and walls that fall apart, pitfalls, the rolling stone, roofs, doors, treasure
 * boxes and fires (the whole original file, 8013C20C-8013E77C). Names are guesses, except those in the strings.
 *
 * Most events are processes. Their scripts are at the place of the original among the functions, which gives the order of
 * the constants (the names of the scripts are objects of their own) and of .data, where the jump table of fn_8013D0A8
 * lies between the third script and the fourth; fn_8013E710 reaches all the scripts from the first one. */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on

struct Color { u8 r, g, b, a; };
struct Words { u32 a, b, c; }; /* a Vec copied as words */

/* Head of every process (struct Proc of rJ_800799AC/proc.h). */
struct Proc {
    u8 pad0[0x18];
    void* parent; /* 0x18 */
    u8 pad1C[0x30 - 0x1C];
};

/* A model or effect process started by name (struct ModelProc of rK_800CF8BC/fn_800E1E00.cpp). */
struct EffectData {
    u8 pad0[0x18];
    u32 flags; /* 0x18: 0x10 hidden */
};
struct Effect : Proc {
    EffectData* d; /* 0x30 */
};

/* An object on a map tile (rO_80065D64/trap.h). The events leave one behind: fn_80138FF8 brings a loaded map into the
 * same state with them. */
struct Trap {
    s8 x, y;
    u8 type; /* 6 a fire, 9 a pitfall, 10 a place to push the stone from, 0x12 a mesh that a unit set off, 0x13 flames,
                0x25 destroyed, 0x26 open pit, 0x27 the stone is gone */
    s8 ext;
    s8 d[4];
};

/* The command in progress; only the acting unit is used here. */
struct Command {
    void* unit; /* 0x00 */
    u8 pad4[0x130 - 4];
};

/* E_BuildDest: a door or a wall falls apart. */
struct DestProc : Proc {
    int x, y;     /* 0x30: its tile */
    Mesh* whole;  /* 0x38: the mesh that falls */
    Mesh* broken; /* 0x3C: what is left of it, or 0 */
    Mesh* light;  /* 0x40: 0x10000000 mesh of the tile, or 0 */
    Mesh* extra;  /* 0x44: 0x40000000 mesh of the tile, falls too, or 0 */
    int t;        /* 0x48 */
    int time;     /* 0x4C: frames it takes */
};

/* E_BuildPitFall, E_BuildDoorOpen, E_BuildDoorClose and E_BuildTBox: one mesh. */
struct MeshProc : Proc {
    Mesh* mesh; /* 0x30 */
};

/* E_BuildRoofOpen and E_BuildRoofClose: a roof with the meshes connected to it. */
struct RoofProc : Proc {
    Mesh* list[16]; /* 0x30 */
    int n;          /* 0x70 */
    int t;          /* 0x74 */
};

/* The rolling stone, allocated by fn_8013CCA4. */
struct Stone {
    Mesh* mesh;       /* 0x00 */
    Effect* dust;     /* 0x04 */
    void* unit;       /* 0x08: the unit that pushes it */
    s16 x0C;          /* 0x0C */
    u8 dir;           /* 0x0E: direction of the step: 1 left, 2 right, 4 down, 8 up */
    u8 step;          /* 0x0F: index of the next step in path */
    u8 toX, toY;      /* 0x10: tile the step ends on */
    u8 fromX, fromY;  /* 0x12: tile it starts on */
    f32 x, y, z;      /* 0x14 */
    f32 fall;         /* 0x20: falling speed */
    Vec axis;         /* 0x24: axis it turns around */
    f32 speed;        /* 0x30: degrees per frame */
    f32 slope;        /* 0x34: acceleration by the slope */
    void* x38;        /* 0x38: argument of fn_8013CCA4, not used here */
    f32 turned;       /* 0x3C: degrees since the last full turn */
    u8 mtx[0x30];     /* 0x40: its rotation */
    u8 path[0x20];    /* 0x70: directions of the steps, closed by 0x40 */
};
struct StoneProc : Proc {
    Stone* s; /* 0x30 */
};

#define MESH_ANGLE(m) (*(s16*)((u8*)(m) + 0xA)) /* in 1/64 degrees */
#define MESH_Z(m) (*(f32*)((u8*)(m) + 0xC))

extern "C" {

extern u32 lbl_804CB700;     /* 0x8001: the scene is being skipped */
extern u8 lbl_803CAB38[];    /* the state of the map (camera target) */
extern u8 lbl_803CB770[];    /* the objects on the tiles */
extern u8 lbl_803EC898[];    /* the map */
extern Command lbl_803CA870;
extern int lbl_803E7320[];   /* the units in the way of the stone: number, entries */

/* processes */
extern Proc* fn_80081050(void* script, void* parent);
extern Proc* fn_800811E4(void* script, void* parent); /* the same, and a parent process waits for its end */
extern void fn_80081A90(void* proc);                  /* end a process */
extern void fn_80083B78(void* proc);                  /* end its 0x201A command */
extern void fn_80083DC4(void* proc, int label);       /* go to a label of its script */
extern void fn_800846BC(void* script);                /* end the processes of a script */
extern int fn_800E44CC(void);                         /* is an effect still running? */
extern int fn_801774DC(void* proc, int frames);       /* wait; any key ends it */

/* map model and its meshes */
extern MapModel* fn_8013B9A8(void);
extern u32 fn_8013B9CC(void);            /* is it loaded? */
extern void fn_801379F8(MapModel*, int); /* rebuild the tile data from it */
extern int fn_8013599C(MapModel*, int x, int y, u32 need, u32 reject, Mesh** list); /* the meshes of a tile whose
                                                                                       group has these flags */
extern Mesh* fn_80135800(MapModel*, int x, int y, u32 need, u32 reject); /* one of them */
extern Mesh* fn_80135A54(MapModel*, int x, int y, u32 need, u32 reject); /* the same, or one of a neighbour tile */
extern int fn_80135F88(MapModel*, Mesh*, Mesh** list); /* the meshes connected to one */
extern void* fn_8013A890(MapModel*, Mesh*);            /* the sound attached to a mesh */
extern int fn_801CA1D8(Mesh*);                         /* has it an animation (group flag 0x200)? */
extern int fn_801CA248(Mesh*);                         /* hidden? */
extern int fn_801CA260(Mesh*);                         /* visible? */
extern void fn_801CA2C4(Mesh*);                        /* first frame of its animation */
extern void fn_801CA300(Mesh*);                        /* last frame of it */
extern void fn_801CA33C(Mesh*, u8 light, int apply);
extern void fn_801CA388(Mesh*, Color);
extern void fn_801CA3DC(Mesh*, u8 alpha);
extern void fn_801CA3E4(Mesh*, int show);
extern void fn_801CA434(Mesh*, void* mtx);
extern void fn_801CA444(Mesh*, int apply);
extern void fn_801CA49C(Mesh*, int apply);
extern void fn_801CA4FC(Mesh*, int apply);
extern void fn_801CA568(Mesh*, int apply);
extern void fn_801CA5D4(Vec*, Mesh*);                      /* its middle */
extern void fn_801CAA24(Mesh*, void* parent, int kind);    /* play its animation */
extern void fn_801CB0A4(Mesh*, void* parent, Color, int);  /* fade to a colour */
extern void fn_801CB3B4(Mesh*, void* parent, int time);    /* fade in */
extern void fn_801CB5EC(Mesh*, void* parent, int light, int time);

/* the map, its tiles and units */
extern void fn_800620A8(void*, f32 x, f32 y); /* move the camera to a tile */
extern Trap* fn_80066130(void*, int x, int y, int type);
extern Trap* fn_800661A0(void*, int x, int y, int type, int ext); /* add an object */
extern void fn_8006625C(void*, int x, int y, int type);           /* remove it */
extern f32 fn_801142F0(void*, f32 x, f32 y);                      /* height */
extern f32 fn_80116E84(void*, int x, int y, u8 dir);              /* slope */
extern u8 fn_80118130(void*, int x, int y);                       /* terrain */
extern void fn_80118380(void*, s8 x, s8 y, const char* sound);    /* play a sound at a tile */
extern int fn_8011800C(const u8* from, u8* to);                   /* copy a path */
extern void* fn_800CFB0C(void* entry);                            /* unit of an entry */
extern void* fn_800CFD18(void* list, int i);
extern void fn_800F6604(void* unit, const char* anim); /* read an animation */
extern void fn_800F7790(Vec*, void* unit); /* its position */
extern void* fn_8012CF28(int x, int y);    /* the unit on a tile */
extern void fn_8012D908(void);             /* put the units on the ground of their tiles again */
extern void fn_80102C6C(void* unit, const char* anim, int, int, int); /* play it */
#if TARGET_PC
extern FE10_PROTO void fn_801035CC(void*, ptr32<const void>, ptr32<const void>, int, int, p32arg);
extern FE10_PROTO void fn_80102CD8(void*, p32arg, p32arg, p32arg);
extern FE10_PROTO void fn_80103234(void*, int, int, p32arg);
#else
extern void fn_801035CC(void* unit, void* done, void* arg, int x, int y, int); /* walk to a tile, then call done(arg) */
extern void fn_80102CD8(void* unit, int, int, int); /* E_MuTransfer */
extern void fn_80103234(void* unit, int, int, int); /* E_MuFlash */
#endif

/* effects and sounds */
extern void fn_800E24F8(const char* name); /* read the files of an effect */
extern Effect* fn_800E3810(const char* name, void* parent);
extern Effect* fn_800E3A10(const char* name, void* parent);
extern Effect* fn_800E4060(const char* name, void* parent);
extern void fn_800E48AC(Effect*, f32 x, f32 y, f32 z);
extern void fn_800E48C8(Effect*, Vec*);
extern void fn_800E49AC(Effect*, f32 angle);
extern void fn_800E4B20(Effect*, int time); /* end it */
extern void fn_800E5878(Effect*, void* unit);
extern void fn_802549C4(f32, const char* sound, Vec* pos);
extern void fn_80272624(void* sound, f32 volume);
extern void fn_8013C14C(f32 amp, int period, int count, void* parent); /* quake (fn_8013BC74.cpp) */

/* memory and mathematics */
extern void* fn_80078D9C(int size, const char* name, int);
extern void fn_80078E24(void*);
extern f32 fn_8001EF30(f32 from, f32 to, f32 total, f32 now);
extern f64 fn_80295534(f32);                    /* cos */
extern f64 fn_80295940(f32);                    /* sin */
extern void fn_80312318(void*);                 /* PSMTXIdentity */
extern void fn_80312378(void*, void*, void*);   /* PSMTXConcat */
extern void fn_80312654(void*, int axis, f32);  /* PSMTXRotRad */
extern void fn_80312830(void*, f32, Vec* axis); /* PSMTXRotAxisRad */
extern void fn_803128AC(void*, f32, f32, f32);  /* PSMTXTrans */
extern void fn_8031292C(void*, f32, f32, f32);  /* PSMTXScale */
extern void fn_80312DB4(void*, Vec*, Vec*);     /* PSMTXMultVec */

/* The scripts of the events, .data 0x803861A0-0x803863A8. */
extern void* lbl_803861A0[6];  /* E_BuildEventSkip */
extern void* lbl_803861B8[17]; /* E_BuildDest */
extern void* lbl_803861FC[15]; /* E_BuildPitFall */
extern void* lbl_80386268[20]; /* E_BuildRock */
extern void* lbl_803862B8[13]; /* E_BuildRoofOpen */
extern void* lbl_803862EC[13]; /* E_BuildRoofClose */
extern void* lbl_80386320[11]; /* E_BuildDoorOpen */
extern void* lbl_8038634C[11]; /* E_BuildDoorClose */
extern void* lbl_80386378[11]; /* E_BuildTBox */

/* Ends the event it belongs to when the player skips the scene. */
void fn_8013C20C(Proc* p) {
    if (lbl_804CB700 & 0x8001) fn_80081A90(p->parent);
}

/* Words of the scripts:
 *   0x2003 name        0x2004 end callback           0x1008 end another process of this script
 *   0x100A sleep (upper half = frames, 0 = until the next one)          0x100B stop here until a jump
 *   0x1001 label       0x100C goto                   0x1110 wait for the file reads
 *   0x200F call        0x2016 call with the upper half as argument      0x2014 wait while the call returns nonzero
 *   0x201A call every frame until fn_80083B78        0 end */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
#pragma push
#pragma pool_strings off
void* lbl_803861A0[6] = {
    (void*)0x2003, (void*)"E_BuildEventSkip",
    (void*)0x100A,
    (void*)0x201A, (void*)fn_8013C20C,
    0
};
#pragma pop
#endif

void fn_8013C224(void* parent) { fn_80081050(lbl_803861A0, parent); }

/* A unit steps on a tile: plays the animation of its meshes. Those of group flag 0x1000000 mark the tile. */
BOOL fn_8013C234(int x, int y, void* parent) {
    Mesh* list[16];
    int n = fn_8013599C(fn_8013B9A8(), x, y, 0x4200, 0x10, list);
    MapGroup* g;
    Mesh** lp = list;
    int i;
    for (i = 0; i < n; i++) {
        Mesh* m = *lp;
        g = m->group;
        if (!(m->flags & 4)) {
            fn_801CAA24(m, parent, 5);
            if (g->flags & 0x1000000) {
                if (fn_80066130(lbl_803CB770, (s8)x, (s8)y, 0x12) == 0) {
                    fn_800661A0(lbl_803CB770, (s8)x, (s8)y, 0x12, 0);
                }
            }
        }
        lp++;
    }
    return n != 0;
}

void fn_8013C310(DestProc* p) {
    fn_800620A8(lbl_803CAB38, p->x, p->y);
    fn_800E24F8("EID_HOUSEBREAK1");
}

/* Starts the fall. The broken mesh is there already, still transparent. */
void fn_8013C380(DestProc* p) {
    Vec a;
    p->t = 0;
    fn_801CA3DC(p->whole, 0xFF);
    fn_801CA3E4(p->whole, 1);
    if (p->extra) {
        fn_801CA3DC(p->extra, 0xFF);
        fn_801CA3E4(p->extra, 1);
    }
    if (p->broken) {
        fn_801CA3DC(p->broken, 0);
        fn_801CA3E4(p->broken, 1);
        if (fn_801CA1D8(p->broken)) fn_801CAA24(p->broken, 0, 0);
        {
            Effect* e = fn_800E3810("EID_HOUSEBREAK1", p);
            if (e) {
                Vec t;
                fn_801CA5D4(&t, p->broken);
                *(Words*)&a = *(Words*)&t;
                Vec c = a;
                fn_800E48C8(e, &c);
            }
        }
    }
    if (p->light) fn_801CB5EC(p->light, p->parent, 0, 0x3C);
}

/* Every frame of the fall: the whole mesh shakes, sinks and fades out while the broken one fades in. */
void fn_8013C4A4(DestProc* p) {
    u8 m0[0x30];
    u8 m1[0x30];
    u8 m2[0x30];
    u8 m3[0x30];
    Mesh* m = p->whole;
    f32 x, z, rot, ang, y;
    x = m->tx;
    y = m->ty;
    z = MESH_Z(m);
    rot = 0.015625f * MESH_ANGLE(m);
    p->t++;
    z = z + fn_8001EF30(0.0f, 1.0f, p->time, p->t);
    x += 0.01f * (f32)fn_80295940(p->t);
    y = 0.01f * (f32)fn_80295534(p->t) + y;
    fn_8031292C(m0, 0.2f, 0.2f, 0.2f);
    fn_80312654(m1, 'X', 4.712389f);
    fn_80312378(m1, m0, m3);
    fn_803128AC(m2, -0.5f, -0.5f, 0.0f);
    fn_80312378(m2, m3, m3);
    fn_80312654(m1, 'Z', 0.017453292f * rot);
    fn_80312378(m1, m3, m3);
    fn_803128AC(m2, 0.5f, 0.5f, 0.0f);
    fn_80312378(m2, m3, m3);
    fn_803128AC(m2, x, y, z);
    fn_80312378(m2, m3, m3);
    {
        int a = fn_8001EF30(0.0f, 255.0f, p->time, p->t);
        u8 b = 0xFF - a;
        fn_801CA434(p->whole, m3);
        fn_801CA3DC(p->whole, b);
        if (p->extra) {
            fn_801CA434(p->extra, m3);
            fn_801CA3DC(p->extra, b);
        }
        if (p->broken) fn_801CA3DC(p->broken, (u8)a);
    }
    if (p->t >= p->time) fn_80083B78(p);
}

/* End callback: only the broken mesh is left. */
void fn_8013C784(DestProc* p) {
    fn_801CA3E4(p->whole, 0);
    if (p->extra) fn_801CA3E4(p->extra, 0);
    if (p->broken) {
        fn_801CA3DC(p->broken, 0xFF);
        fn_801CA300(p->broken);
        fn_801CA3E4(p->broken, 1);
    }
    if (fn_8013B9CC()) fn_801379F8(fn_8013B9A8(), 1);
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_803861B8[17] = {
    (void*)0x2003, (void*)"E_BuildDest",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_8013C310,
    (void*)0x1110,
    (void*)0x2004, (void*)fn_8013C784,
    (void*)0x200F, (void*)fn_8013C224,
    (void*)0x200F, (void*)fn_8013C380,
    (void*)0x201A, (void*)fn_8013C4A4,
    (void*)0x2014, (void*)fn_800E44CC,
    0
};
#pragma pop
#endif

/* Destroys the door or wall of a tile in `time` frames, 0 at once, less than 0 the usual time. */
DestProc* fn_8013C80C(int x, int y, int time, void* parent) {
    MapModel* mm = fn_8013B9A8();
    int tx;
    int ty;
    Mesh* whole;
    if (mm == 0) return 0;
    whole = fn_80135A54(mm, x, y, 0x800, 0);
    if (whole == 0) return 0;
    {
        tx = whole->tx;
        ty = whole->ty;
        Mesh* broken = fn_80135800(mm, tx, ty, 0x20000, 0);
        Mesh* light = fn_80135A54(mm, tx, ty, 0x10000000, 0);
        Mesh* extra = fn_80135A54(mm, tx, ty, 0x40000000, 0);
        fn_8006625C(lbl_803CB770, tx, ty, 6);
        fn_8006625C(lbl_803CB770, tx, ty, 0x13);
        fn_800661A0(lbl_803CB770, tx, ty, 0x25, 0);
        if (time == 0) {
            fn_801CA3E4(whole, 0);
            if (extra) fn_801CA3E4(extra, 0);
            if (broken) {
                fn_801CA3DC(broken, 0xFF);
                fn_801CA300(broken);
                fn_801CA3E4(broken, 1);
            }
            if (fn_8013B9CC()) fn_801379F8(fn_8013B9A8(), 1);
            return 0;
        } else {
            DestProc* p;
            if (time < 0) time = 0x5A;
            p = (DestProc*)fn_800811E4(lbl_803861B8, parent);
            p->whole = whole;
            p->broken = broken;
            p->light = light;
            p->extra = extra;
            p->time = time;
            p->x = tx;
            p->y = ty;
            return p;
        }
    }
}

void fn_8013C9CC(void) { fn_800E24F8("EID_PITFALL1"); }

void fn_8013C9DC(MeshProc* p) {
    f32 x = 0.5f + p->mesh->tx;
    f32 y = 0.5f + p->mesh->ty;
    f32 z = fn_801142F0(lbl_803EC898, x, y);
    Effect* e = fn_800E3810("EID_PITFALL1", 0);
    if (e) fn_800E48AC(e, x, y, z);
    fn_80118380(lbl_803EC898, (s8)x, (s8)y, "SFX_BMP_PITFALL1");
}

/* The ground over the pit goes (or comes back) like a roof. */
void fn_8013CAF4(MeshProc* p) {
    if (fn_801CA260(p->mesh)) {
        Mesh* m = p->mesh;
        RoofProc* q = (RoofProc*)fn_800811E4(lbl_803862B8, p);
        q->n = fn_80135F88(fn_8013B9A8(), m, q->list);
    } else {
        Mesh* m = p->mesh;
        RoofProc* q = (RoofProc*)fn_800811E4(lbl_803862EC, p);
        q->n = fn_80135F88(fn_8013B9A8(), m, q->list);
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_803861FC[15] = {
    (void*)0x2003, (void*)"E_BuildPitFall",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_8013C9CC,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_8013C9DC,
    (void*)0x0008100A,
    (void*)0x200F, (void*)fn_8013CAF4,
    (void*)0x100A,
    (void*)0x2014, (void*)fn_800E44CC,
    0
};
#pragma pop
#endif

/* Opens the pitfall of a tile. */
void fn_8013CB90(int x, int y, void* parent) {
    Mesh* m;
    fn_8006625C(lbl_803CB770, (s8)x, (s8)y, 9);
    fn_800661A0(lbl_803CB770, (s8)x, (s8)y, 0x26, 0);
    m = fn_80135800(fn_8013B9A8(), x, y, 0x800, 0x10);
    if (m) {
        MeshProc* p = (MeshProc*)fn_800811E4(lbl_803861FC, parent);
        p->mesh = m;
        fn_800620A8(lbl_803CAB38, x, y);
    }
}

/* The unit reached the stone. */
int fn_8013CC7C(void* p) {
    fn_80083DC4(p, 1);
    return 1;
}

/* Makes the stone out of its mesh and reads the effects and the animation of the units in its way. */
void fn_8013CCA4(StoneProc* p, Mesh* m, const u8* path, void* x38) {
    int i;
    p->s = (Stone*)fn_80078D9C(-0x90, "", 0);
    p->s->mesh = m;
    p->s->x38 = x38;
    p->s->x = m->tx;
    p->s->y = m->ty;
    p->s->z = MESH_Z(m);
    p->s->fall = 0.05f;
    p->s->step = 0;
    p->s->turned = 0.0f;
    p->s->speed = 5.0f;
    p->s->slope = 0.0f;
    fn_80312318(p->s->mtx);
    fn_801CA2C4(p->s->mesh);
    {
        Color c = {0x80, 0x80, 0x80, 0xFF};
        fn_801CA388(p->s->mesh, c);
    }
    fn_801CA3E4(p->s->mesh, 1);
    p->s->unit = lbl_803CA870.unit;
    fn_800E24F8("EID_ROLLINGSTONES2");
    fn_800E24F8("EID_ATTK1");
    p->s->dust = fn_800E4060("EID_ROLLINGSTONES1", p);
    if (p->s->dust) p->s->dust->d->flags |= 0x14;
    fn_8011800C(path, p->s->path);
    for (i = 0; i < lbl_803E7320[0]; i++) {
        void* u = fn_800CFB0C(fn_800CFD18(lbl_803E7320, i));
        if (u) fn_800F6604(u, "\x83_\x83\x81\x81[\x83W"); /* "damage", in Shift-JIS */
    }
}

/* Axes the stone turns around when it rolls up, down, left and right. */
static const Vec sAxisUp = {-1.0f, 0.0f, 0.0f};
static const Vec sAxisDown = {1.0f, 0.0f, 0.0f};
static const Vec sAxisLeft = {0.0f, 0.0f, 1.0f};
static const Vec sAxisRight = {0.0f, 0.0f, -1.0f};

/* Starts the next step of the path, or the end of the event. */
void fn_8013CE9C(StoneProc* p) {
    Stone* s;
    p->s->x0C = 0;
    s = p->s;
    if ((u32)s->path[s->step] == 0x40) {
        fn_80083DC4(p, 2);
    } else {
        p->s->fromX = p->s->toX = (u8)(0.5f + s->x);
        p->s->fromY = p->s->toY = (u8)(0.5f + p->s->y);
        s = p->s;
        s->dir = s->path[s->step++];
        switch (p->s->dir) {
        case 8: {
            Vec v = sAxisUp;
            p->s->axis = v;
            p->s->toY = p->s->fromY - 1;
            break;
        }
        case 4: {
            Vec v = sAxisDown;
            p->s->axis = v;
            p->s->toY = p->s->fromY + 1;
            break;
        }
        case 1: {
            Vec v = sAxisLeft;
            p->s->axis = v;
            p->s->toX = p->s->fromX - 1;
            break;
        }
        case 2: {
            Vec v = sAxisRight;
            p->s->axis = v;
            p->s->toX = p->s->fromX + 1;
            break;
        }
        }
    }
}

static inline int DirIdx(u8 d) {
    switch (d) {
    case 1: return 2;
    case 2: return 1;
    case 4: return 8;
    case 8: return 4;
    }
    return 0x40;
}

/* Places the mesh of the stone and its dust. */
void fn_8013D0A8(StoneProc* p) {
    u8 mS[0x30];
    u8 mR[0x30];
    u8 mT[0x30];
    u8 mO[0x30];
    Vec v;
    MapModel* mm = fn_8013B9A8();
    fn_80312830(mR, 0.017453292f * p->s->speed, &p->s->axis);
    fn_80312378(mR, p->s->mtx, p->s->mtx);
    fn_803128AC(mT, -2.5f, -2.0f, -2.5f);
    fn_80312378(p->s->mtx, mT, mR);
    fn_803128AC(mT, 2.5f, 2.0f, 2.5f);
    fn_80312378(mT, mR, mO);
    {
        f32 sc = mm->scale;
        fn_8031292C(mS, sc, sc, sc);
        fn_80312378(mS, mO, mO);
        fn_803128AC(mT, 5.0f * (p->s->x * sc), 5.0f * (-p->s->z * sc), 5.0f * (p->s->y * sc));
    }
    fn_80312378(mT, mO, mO);
    fn_80312378(mm->xe4, mO, mO);
    fn_801CA434(p->s->mesh, mO);
    {
        Stone* s = p->s;
        f32 a = s->turned;
        int ia = a / 180.0f;
        int ib = (a + s->speed) / 180.0f;
        if (a == 0.0f || ia != ib) {
            v.x = 0.5f + s->x;
            v.y = 0.5f + s->y;
            v.z = s->z;
            {
                Vec c;
                c = v;
                fn_802549C4(0.0f, "SFX_BMP_ROCK_FALL2", &c);
            }
        }
    }
    p->s->turned += p->s->speed;
    if (p->s->turned > 360.0f) p->s->turned -= 360.0f;
    if (p->s->turned < -360.0f) p->s->turned += 360.0f;
    if (p->s->dust) {
        int ang;
        f32 fx = 0.5f + p->s->x;
        f32 fy = 0.5f + p->s->y;
        f32 fz = p->s->z;
        switch (DirIdx(p->s->dir)) {
        case 4: ang = 0; break;
        case 6: ang = 0x2D; break;
        case 2: ang = 0x5A; break;
        case 10: ang = 0x87; break;
        case 8: ang = 0xB4; break;
        case 9: ang = 0xE1; break;
        case 1: ang = 0x10E; break;
        case 5: ang = 0x13B; break;
        default: ang = 0; break;
        }
        fn_800E48AC(p->s->dust, fx, fy, fz);
        fn_800E49AC(p->s->dust, ang);
        p->s->dust->d->flags &= ~0x10;
    }
}

static const Vec sUp = {0.0f, 1.0f, 0.0f};

/* Every frame of a step: rolls on, faster downhill, hits the unit on a new tile and stays on the ground. */
void fn_8013D404(StoneProc* p) {
    u8 mtx[0x30];
    Vec up = sUp;
    fn_80312830(mtx, 1.57079637f, &p->s->axis);
    fn_80312DB4(mtx, &up, &up);
    {
        f32 half;
        f32 uz;
        f32 d;
        f32 dx;
        f32 dz;
        Stone* s;
        int ax;
        int ay;
        int bx;
        int by;
        d = 3.14159274f * p->s->speed / 360.0f;
        half = 0.5f;
        s = p->s;
        dx = up.x * d;
        uz = up.z;
        dz = uz * d;
        ax = half + s->x;
        ay = half + s->y;
        s->x += dx;
        p->s->y += dz;
        s = p->s;
        bx = half + s->x;
        by = half + s->y;
        p->s->slope = 0.25f * fn_80116E84(lbl_803EC898, (s8)(int)(half + s->x), (s8)(int)(half + s->y), s->dir);
        p->s->speed += p->s->slope;
        if (p->s->speed > 15.0f) p->s->speed = 15.0f;
        if (p->s->speed < 5.0f) p->s->speed = 5.0f;
        s = p->s;
        if ((int)s->x > s->fromX || (int)s->y > s->fromY || (int)(1.0f + s->x) < s->fromX || (int)(1.0f + s->y) < s->fromY) {
            if ((u32)s->path[s->step] == 0x40) {
                int v = s->toX;
                s->x = v;
                v = p->s->toY;
                p->s->y = v;
            }
            fn_80083B78(p);
        }
        if (ax != bx || ay != by) {
            void* u = fn_8012CF28(bx, by);
            if (u) {
                fn_80102C6C(u, "\x83_\x83\x81\x81[\x83W", 8, 0, 0);
                fn_80102CD8(u, -1, 0x10, 0);
                fn_80103234(u, 1, 2, 0);
                {
                    Effect* e = fn_800E3810("EID_ATTK1", p);
                    if (e) fn_800E5878(e, u);
                }
                {
                    Vec b;
                    Vec a;
                    fn_800F7790(&a, u);
                    b = a;
                    fn_802549C4(0.0f, "SFX_BMP_DAMAGE_DOWN1", &b);
                }
            }
        }
    }
    {
        f32 h = fn_801142F0(lbl_803EC898, 0.5f + p->s->x, 0.5f + p->s->y);
        Stone* s = p->s;
        if (s->z < h) {
            s->fall *= 1.05f;
        } else {
            s->fall = 0.05f;
        }
        s = p->s;
        s->z += s->fall;
        if (p->s->z > h) p->s->z = h;
    }
    fn_8013D0A8(p);
    fn_800620A8(lbl_803CAB38, p->s->x, p->s->y);
}

/* End of the path: the stone breaks. */
void fn_8013D7B4(StoneProc* p) {
    p->s->speed = 0.0f;
    fn_80312318(p->s->mtx);
    fn_8013D0A8(p);
    fn_801CAA24(p->s->mesh, p, 0);
    {
        Color c = {0x80, 0x80, 0x80, 0};
        fn_801CB0A4(p->s->mesh, p, c, 0x3C);
    }
    {
        Vec c;
        Vec v;
        Stone* s = p->s;
        v.x = 0.5f + s->x;
        v.y = 0.5f + s->y;
        v.z = s->z;
        *(Words*)&c = *(Words*)&v;
        {
            Vec d;
            d = c;
            fn_802549C4(0.0f, "SFX_BMP_ROCK_BREAK1", &d);
        }
        lbl_804CB5B8->vA8(8);
        fn_8013C14C(30.0f, 6, 2, p);
        {
            Effect* e = fn_800E3A10("EID_ROLLINGSTONES2", p);
            if (e) {
                Vec b = v;
                fn_800E48C8(e, &b);
            }
        }
    }
    if (p->s->dust) {
        fn_800E4B20(p->s->dust, -1);
        p->s->dust = 0;
    }
}

/* End callback: the stone is gone. */
void fn_8013D944(StoneProc* p) {
    fn_801CA3E4(p->s->mesh, 0);
    if (fn_8013B9CC()) fn_801379F8(fn_8013B9A8(), 1);
    fn_80078E24(p->s);
    p->s = 0;
}

/* The unit that pushes the stone walks to it. */
void fn_8013D9A4(StoneProc* p) {
    Stone* s = p->s;
    if (s->unit == 0) {
        fn_80083DC4(p, 1);
    } else {
        fn_801035CC(s->unit, (void*)fn_8013CC7C, p, (int)s->x, (int)s->y, 0);
    }
}

void fn_8013DA14(StoneProc* p) { fn_8013CE9C(p); }
void fn_8013DA18(StoneProc* p) { fn_8013D404(p); }
void fn_8013DA1C(StoneProc* p) { fn_8013D7B4(p); }

#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_80386268[20] = {
    (void*)0x2003, (void*)"E_BuildRock",
    (void*)0x2004, (void*)fn_8013D944,
    (void*)0x100A,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_8013D9A4,
    (void*)0x100B,
    (void*)0x00011001,
    (void*)0x200F, (void*)fn_8013DA14,
    (void*)0x201A, (void*)fn_8013DA18,
    (void*)0x0001100C,
    (void*)0x00021001,
    (void*)0x200F, (void*)fn_8013DA1C,
    (void*)0x100A,
    0
};
#pragma pop
#endif

/* Lets the stone of a tile roll along a path. */
void fn_8013DA20(int x, int y, const u8* path, void* x38, void* parent) {
    Mesh* m;
    fn_8006625C(lbl_803CB770, (s8)(x - 1), (s8)y, 10);
    fn_8006625C(lbl_803CB770, (s8)(x + 1), (s8)y, 10);
    fn_8006625C(lbl_803CB770, (s8)x, (s8)(y - 1), 10);
    fn_8006625C(lbl_803CB770, (s8)x, (s8)(y + 1), 10);
    fn_800661A0(lbl_803CB770, (s8)x, (s8)y, 0x27, 0);
    m = fn_80135800(fn_8013B9A8(), x, y, 0x10000, 0);
    if (m) fn_8013CCA4((StoneProc*)fn_800811E4(lbl_80386268, parent), m, path, x38);
}

void fn_8013DB18(RoofProc* p) {
    int i;
    p->t = 0;
    for (i = 0; i < p->n; i++) p->list[i]->flags |= 8;
    fn_801379F8(fn_8013B9A8(), 1);
    fn_8012D908();
}

/* Every frame: the roof fades out in 60 frames. */
void fn_8013DB7C(RoofProc* p) {
    int i;
    p->t++;
    for (i = 0; i < p->n; i++) {
        Mesh* m = p->list[i];
        int v = fn_8001EF30(255.0f, 0.0f, 60.0f, p->t);
        fn_801CA3DC(m, (u8)v);
        if (m->group->flags & 0x10000000) fn_801CA33C(m, (u8)v, 1);
    }
    if (p->t == 0x3C) fn_80083B78(p);
}

void fn_8013DC68(RoofProc* p) {
    int i;
    if (fn_8013B9CC()) {
        for (i = 0; i < p->n; i++) {
            Mesh* m = p->list[i];
            if (i == p->n - 1) {
                fn_801CA444(m, 1);
            } else {
                fn_801CA444(m, 0);
            }
        }
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_803862B8[13] = {
    (void*)0x2003, (void*)"E_BuildRoofOpen",
    (void*)0x1008,
    (void*)0x100A,
    (void*)0x2004, (void*)fn_8013DC68,
    (void*)0x200F, (void*)fn_8013C224,
    (void*)0x200F, (void*)fn_8013DB18,
    (void*)0x201A, (void*)fn_8013DB7C,
    0
};
#pragma pop
#endif

/* Opens a roof. */
void fn_8013DCF0(Mesh* m, void* parent) {
    RoofProc* q = (RoofProc*)fn_800811E4(lbl_803862B8, parent);
    q->n = fn_80135F88(fn_8013B9A8(), m, q->list);
}

void fn_8013DD44(RoofProc* p) {
    int i;
    p->t = 0;
    for (i = 0; i < p->n; i++) p->list[i]->flags &= ~0xC;
}

/* Every frame: the roof fades in in 60 frames. */
void fn_8013DD80(RoofProc* p) {
    int i;
    p->t++;
    for (i = 0; i < p->n; i++) {
        Mesh* m = p->list[i];
        int v = fn_8001EF30(0.0f, 255.0f, 60.0f, p->t);
        fn_801CA3DC(m, (u8)v);
        if (m->group->flags & 0x10000000) fn_801CA33C(m, (u8)v, 1);
    }
    if (p->t == 0x3C) fn_80083B78(p);
}

void fn_8013DE6C(RoofProc* p) {
    int i;
    if (fn_8013B9CC()) {
        for (i = 0; i < p->n; i++) {
            Mesh* m = p->list[i];
            if (i == p->n - 1) {
                fn_801CA49C(m, 1);
            } else {
                fn_801CA49C(m, 0);
            }
        }
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_803862EC[13] = {
    (void*)0x2003, (void*)"E_BuildRoofClose",
    (void*)0x1008,
    (void*)0x100A,
    (void*)0x2004, (void*)fn_8013DE6C,
    (void*)0x200F, (void*)fn_8013C224,
    (void*)0x200F, (void*)fn_8013DD44,
    (void*)0x201A, (void*)fn_8013DD80,
    0
};
#pragma pop
#endif

/* Closes a roof. */
void fn_8013DEF4(Mesh* m, void* parent) {
    RoofProc* q = (RoofProc*)fn_800811E4(lbl_803862EC, parent);
    q->n = fn_80135F88(fn_8013B9A8(), m, q->list);
}

/* The door opens, and the roof behind it with it. */
void fn_8013DF48(MeshProc* p) {
    Mesh* m;
    Mesh* o;
    p->mesh->flags |= 8;
    fn_801379F8(fn_8013B9A8(), 1);
    fn_8012D908();
    fn_801CAA24(p->mesh, p, 0);
    m = p->mesh;
    o = fn_80135A54(fn_8013B9A8(), m->tx, m->ty, 0x800, 0x10);
    if (o && fn_801CA260(o)) {
        RoofProc* q = (RoofProc*)fn_800811E4(lbl_803862B8, p);
        q->n = fn_80135F88(fn_8013B9A8(), o, q->list);
    }
}

void fn_8013E014(MeshProc* p) {
    if (fn_8013B9CC()) fn_801CA4FC(p->mesh, 1);
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_80386320[11] = {
    (void*)0x2003, (void*)"E_BuildDoorOpen",
    (void*)0x100A,
    (void*)0x2004, (void*)fn_8013E014,
    (void*)0x200F, (void*)fn_8013C224,
    (void*)0x200F, (void*)fn_8013DF48,
    (void*)0x100A,
    0
};
#pragma pop
#endif

/* Opens a door. */
void fn_8013E054(Mesh* m, void* parent) { ((MeshProc*)fn_800811E4(lbl_80386320, parent))->mesh = m; }

/* The door closes, and the roof behind it with it. */
void fn_8013E08C(MeshProc* p) {
    Mesh* m;
    Mesh* o;
    p->mesh->flags &= ~8;
    fn_801379F8(fn_8013B9A8(), 1);
    fn_8012D908();
    fn_801CAA24(p->mesh, p, 1);
    m = p->mesh;
    o = fn_80135A54(fn_8013B9A8(), m->tx, m->ty, 0x800, 0);
    if (o && fn_801CA248(o)) {
        RoofProc* q = (RoofProc*)fn_800811E4(lbl_803862EC, p);
        q->n = fn_80135F88(fn_8013B9A8(), o, q->list);
    }
}

void fn_8013E158(MeshProc* p) {
    if (fn_8013B9CC()) fn_801CA568(p->mesh, 1);
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_8038634C[11] = {
    (void*)0x2003, (void*)"E_BuildDoorClose",
    (void*)0x100A,
    (void*)0x2004, (void*)fn_8013E158,
    (void*)0x200F, (void*)fn_8013C224,
    (void*)0x200F, (void*)fn_8013E08C,
    (void*)0x100A,
    0
};
#pragma pop
#endif

/* Closes a door. */
void fn_8013E198(Mesh* m, void* parent) { ((MeshProc*)fn_800811E4(lbl_8038634C, parent))->mesh = m; }

void fn_8013E1D0(void) { fn_800E24F8("EID_TBOX"); }

/* The lid opens, with the light out of the box. */
void fn_8013E1E0(MeshProc* p) {
    Mesh* m = p->mesh;
    int x = m->tx;
    int y = m->ty;
    Effect* e;
    fn_801CAA24(m, p, 0);
    e = fn_800E3A10("EID_TBOX", p);
    if (e) {
        fn_800E48AC(e, 0.5f + x, 0.5f + y, fn_801142F0(lbl_803EC898, 0.5f + x, 0.5f + y));
        fn_800E49AC(e, 0.015625f * MESH_ANGLE(p->mesh));
    }
}

#if !TARGET_PC
#pragma push
#pragma pool_strings off
void* lbl_80386378[11] = {
    (void*)0x2003, (void*)"E_BuildTBox",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_8013E1D0,
    (void*)0x1110,
    (void*)0x200F, (void*)fn_8013E1E0,
    (void*)0x00082016, (void*)fn_801774DC,
    0
};
#pragma pop
#endif

/* Opens a treasure box. */
void fn_8013E314(Mesh* m, void* parent) { ((MeshProc*)fn_800811E4(lbl_80386378, parent))->mesh = m; }

#if !TARGET_PC
/* A path of eight steps down follows the name of E_BuildTBox (0x803697A8, 9 bytes). No function of the DOL uses it: it
 * is the initialiser of a local variable of a function that the link dropped, probably a test of the rolling stone.
 * This stand-in holds its place and is dropped as well (force_active off; declared, so the TU generator keeps it). */
void fe10_pool_order_8013E34C(int x, int y, void* parent);
#pragma push
#pragma force_active off
void fe10_pool_order_8013E34C(int x, int y, void* parent) {
    u8 path[] = {4, 4, 4, 4, 4, 4, 4, 4, 0x40};
    fn_8013DA20(x, y, path, 0, parent);
}
#pragma pop
#endif

/* Lights the fire of a tile in `time` frames. `ext` goes into the object of the tile. */
void fn_8013E34C(int x, int y, s8 ext, int time, void* parent) {
    Mesh* r;
    MapModel* mm = fn_8013B9A8();
    if (mm) {
        Mesh* m = fn_80135A54(mm, x, y, 0x10000000, 0x10);
        if (m) {
            fn_801CB5EC(m, parent, 0xFF, time);
            x = m->tx;
            y = m->ty;
            if (time > 0) {
                switch (fn_80118130(lbl_803EC898, x, y)) {
                case 0x2C:
                    fn_80118380(lbl_803EC898, x, y, "SFX_BMP_BONFIRE_ON1");
                    break;
                case 0xAA:
                    fn_80118380(lbl_803EC898, x, y, "SFX_BMP_0304_FIRE_ON1");
                    break;
                case 0x80:
                    fn_80118380(lbl_803EC898, x, y, "SFX_BMP_HOUSE_FIRE1");
                    break;
                }
            }
            {
                void* e = fn_8013A890(mm, m);
                if (e) fn_80272624(e, 1.0f);
            }
            {
                r = fn_80135800(mm, x, y, 0x40000000, 0x10);
                if (r) {
                    fn_801CA3DC(r, 0);
                    fn_801CA3E4(r, 1);
                    fn_801CB3B4(r, parent, time);
                    fn_800661A0(lbl_803CB770, x, y, 0x13, 0);
                }
            }
        }
        {
            Trap* q = fn_800661A0(lbl_803CB770, (s8)x, (s8)y, 6, 0);
            q->x = x;
            q->y = y;
            q->type = 6;
            q->ext = ext;
            q->d[0] = ext;
        }
    }
}

/* Puts the fire of a tile out in `time` frames. */
void fn_8013E530(int x, int y, int time, void* parent) {
    Vec a1;
    Vec a2;
    MapModel* mm = fn_8013B9A8();
    if (mm) {
        Mesh* m = fn_80135A54(mm, x, y, 0x10000000, 0x10);
        if (m) {
            fn_801CB5EC(m, parent, 0, time);
            x = m->tx;
            y = m->ty;
            if (time > 0) {
                switch (fn_80118130(lbl_803EC898, x, y)) {
                case 0x2C:
                    fn_80118380(lbl_803EC898, x, y, "SFX_BMP_BONFIRE_OFF1");
                    break;
                case 0x80: {
                    Effect* e = fn_800E3810("EID_FIREFIGHTING1", parent);
                    if (e) {
                        Vec t;
                        fn_801CA5D4(&t, m);
                        *(Words*)&a1 = *(Words*)&t;
                        Vec c = a1;
                        fn_800E48C8(e, &c);
                    }
                    break;
                }
                case 0x20: {
                    Effect* e = fn_800E3810("EID_AURA_SINGLE_VANISH", parent);
                    if (e) {
                        Vec t;
                        fn_801CA5D4(&t, m);
                        *(Words*)&a2 = *(Words*)&t;
                        Vec c = a2;
                        fn_800E48C8(e, &c);
                    }
                    break;
                }
                }
            }
            {
                void* e = fn_8013A890(mm, m);
                if (e) fn_80272624(e, 0.0f);
            }
        }
        fn_8006625C(lbl_803CB770, (s8)x, (s8)y, 6);
    }
}

/* Ends all the events. */
void fn_8013E710(void) {
    fn_800846BC(lbl_80386378);
    fn_800846BC(lbl_8038634C);
    fn_800846BC(lbl_80386320);
    fn_800846BC(lbl_803862EC);
    fn_800846BC(lbl_803862B8);
    fn_800846BC(lbl_80386268);
    fn_800846BC(lbl_803861B8);
    fn_800846BC(lbl_803861FC);
}

} /* extern "C" */
