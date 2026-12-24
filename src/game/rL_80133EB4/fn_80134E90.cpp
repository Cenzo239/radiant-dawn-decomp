/* Small functions of the map model file (80133EB4-8013BC74): setters of the display settings, accessors and lookups.
 * Names are guesses. */
#include "game/rL_80133EB4/map3d.h"
#include "game/rL_80133EB4/u_80134140.h"
#pragma auto_inline off

extern "C" {

extern int fn_80135C44(MapModel*, Mesh*, Mesh**, int); /* collect connected meshes */
extern void fn_8013A054(MapModel*);                    /* free what the map model holds */
extern void fn_80078E24(void*);                        /* free */

/* Sets the fog of war mode. */
void fn_80134E90(u8 mode) { lbl_804CB830 = mode; }

/* Sets the fog. */
void fn_80134E98(
#if TARGET_PC
u8 type, u8 start, u8 end, Color color
#else
u8 type, u8 start, u8 end, const Color& color
#endif
) {
    lbl_804CB839 = type;
    lbl_804CB83A = start;
    lbl_804CB83B = end;
    lbl_804CB83C = color;
}

/* Width of the border around the playable tiles. */
u8 fn_8013554C(MapModel* mm) { return mm->xb0; }

/* Has a mesh group any of these flags? */
int fn_801357C8(MapModel* mm, u32 flags) {
    int i;
    MapGroup* g = mm->group;
    for (i = 0; i < mm->nGroup; i++) {
        if (g->flags & flags) return 1;
        g++;
    }
    return 0;
}

int fn_80135F88(MapModel* mm, Mesh* m, Mesh** list) { return fn_80135C44(mm, m, list, 0); }

/* Scale of the minimap: its pixels per tile. */
f32 fn_80138698(void) {
    MiniMap* m = lbl_804CB85C;
    f32 n = m->texW;
    f32 d = m->w;
    return n / d;
}

/* What MapModel::lights holds here: sounds attached to a mesh. */
struct MeshSound {
    u8 pad0[0x14];
    Mesh* mesh; /* 0x14 */
};
struct MapSounds {
    u8 pad0[0x114];
    MeshSound e[16]; /* 0x114 */
};

/* The sound attached to a mesh. */
MeshSound* fn_8013A890(MapSounds* mm, Mesh* mesh) {
    MeshSound* e;
    int i;
    if (mesh) {
        e = mm->e;
        for (i = 0; i < 16; i++) {
            if (e->mesh == mesh) return &mm->e[i];
            e++;
        }
    }
    return 0;
}

/* Two lists of objects in the map model: up to 8, and 4 more, which fn_80134F90 reads. */
struct MapLists {
    u8 pad0[0x1C];
    void* tbl[8]; /* 0x1C */
    u32 w[4];     /* 0x3C */
};

void fn_8013B1F4(MapLists* mm) {
    int i;
    for (i = 0; i < 8; i++) mm->tbl[i] = 0;
}

void fn_8013B21C(MapLists* mm, void* x) {
    int i;
    for (i = 0; i < 8; i++) {
        if (mm->tbl[i] == x) return;
        if (mm->tbl[i] == 0) {
            mm->tbl[i] = x;
            return;
        }
    }
}

void* fn_8013B260(MapLists* mm, int i) { return mm->tbl[i]; }

void fn_8013B270(MapLists* mm) {
    int i;
    for (i = 0; i < 4; i++) mm->w[i] = 0;
}

struct MeshModel {
    u8 pad0[0x14];
    u32 flags; /* 0x14: flags of the model inside the mesh */
    u8 pad18[0xD0 - 0x18];
};
struct MapMeshes {
    u8 pad0[0xC];
    MeshModel* mesh; /* 0x0C */
    u8 pad10[0x52 - 0x10];
    s16 nMesh;       /* 0x52 */
};

/* Flips flags of every mesh's model. */
void fn_8013B288(MapMeshes* mm, u32 flags) {
    MeshModel* m = mm->mesh;
    int i;
    for (i = 0; i < mm->nMesh; i++) {
        m->flags ^= flags;
        m++;
    }
}

/* Deletes the map model. */
void fn_8013B974(void) {
    fn_8013A054(lbl_804CB860);
    fn_80078E24(lbl_804CB860);
    lbl_804CB860 = 0;
}

MapModel* fn_8013B9A8(void) { return lbl_804CB860; }

/* Its E_MapDisp process. */
u32 fn_8013B9B0(void) {
    MapModel* mm = lbl_804CB860;
    if (mm == 0) return 0;
    return *(u32*)&mm->x10;
}

/* Is the map loaded? */
u32 fn_8013B9CC(void) {
    MapModel* mm = lbl_804CB860;
    if (mm == 0) return 0;
    return mm->flags >> 30 & 1;
}

} /* extern "C" */
