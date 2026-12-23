/* fn_80138FF8 (0x96C): replays the saved map objects ("traps") on the map model after a load: doors, roofs, breakable
 * blocks and other switched meshes (names guessed).
 *
 * What decides the code:
 * - The lookup hands its index out through a reference and FindNear gives it a local of its own (k), which is then
 *   coloured before the direction counter (r28, r27). As a local of the lookup the index is one inline level deeper and
 *   the two registers are swapped (10 words), unless the file is built with -ipa file, which breaks matched neighbours.
 * - The lookup reads m->group->flags twice. With `u32 f = m->group->flags;` 272 words differ. */
#include "game/rL_80133EB4/map3d.h"

/* Map object, 8 bytes (rO_80065D64/trap.h). */
struct Trap {
    s8 x, y;
    u8 type;
    s8 ext;
    u8 d[4];
};
struct TrapList {
    Trap* traps;
    int n;
    char* strs;
    int strn;
};
/* What MapModel::lights holds here: sounds attached to a mesh. */
struct MeshSound {
    u8 pad0[0x14];
    Mesh* mesh; /* 0x14 */
};

extern "C" {
extern TrapList lbl_803CB770;
extern u8 lbl_803EC898[]; /* the battle map */
extern int fn_800660E8(TrapList*); /* number of traps */
extern void fn_80065E4C(Trap*, int);
extern int fn_801CA274(Mesh*, int, int); /* does the mesh cover the tile? */
extern void fn_801CA300(Mesh*);
extern void fn_801CA4FC(Mesh*, int);
extern void fn_801CA444(Mesh*, int);
extern void fn_801CA3E4(Mesh*, int);
extern void fn_801CA33C(Mesh*, int, int);
extern int fn_80135C44(MapModel*, Mesh*, Mesh**, int); /* collect connected meshes */
extern int fn_8013599C(MapModel*, int, int, u32, u32, Mesh**); /* collect meshes at a tile */
extern void fn_80272624(MeshSound*, f32); /* volume */
extern void fn_801379F8(MapModel*, int);
extern void fn_80114D00(void*);
extern void fn_8013A638(MapModel*);
extern void fn_8012D908(void);

static inline int DirBit(int i) {
    switch (i) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 4;
    case 3: return 8;
    }
    return 0x40;
}

static inline int DirX(u32 d) {
    switch (d) {
    case 1: return -1;
    case 2: return 1;
    }
    return 0;
}

static inline int DirY(u32 d) {
    switch (d) {
    case 4: return 1;
    case 8: return -1;
    }
    return 0;
}

/* Same body as fn_80135800: last mesh at (x, y) with every flag of `need` and none of `reject`. `i` gets its index. */
static inline Mesh* FindMeshIndex(MapModel* mm, int& i, int x, int y, u32 need, u32 reject) {
    for (i = mm->nMesh - 1; i >= 0; i--) {
        Mesh* m = MeshAt(mm, i);
        if ((m->group->flags & reject) == 0 && (need == 0 || need == (need & m->group->flags)) && fn_801CA274(m, x, y)) {
            return m;
        }
    }
    return 0;
}

static inline Mesh* FindMesh(MapModel* mm, int x, int y, u32 need, u32 reject) {
    int i;
    return FindMeshIndex(mm, i, x, y, need, reject);
}

/* Same body as fn_80135A54: the lookup on the tile itself, then on its four neighbours. */
static inline Mesh* FindNear(MapModel* mm, int x, int y, u32 need, u32 reject) {
    Mesh* m = FindMesh(mm, x, y, need, reject);
    if (m) return m;
    for (int i = 0; i < 4; i++) {
        u32 d = DirBit(i);
        int k;
        m = FindMeshIndex(mm, k, x + DirX(d), y + DirY(d), need, reject);
        if (m) return m;
    }
    return 0;
}

static inline MeshSound* FindSound(MapModel* mm, Mesh* m) {
    if (m) {
        for (int i = 0; i < 16; i++) {
            if (((MeshSound*)&mm->lights[i])->mesh == m) return (MeshSound*)&mm->lights[i];
        }
    }
    return 0;
}

void fn_80138FF8(MapModel* mm) {
    Mesh* buf[16];
    for (int i = 0; i < fn_800660E8(&lbl_803CB770); i++) {
        Trap* t = &lbl_803CB770.traps[i];
        int x = t->x;
        int y = t->y;
        switch (t->type) {
        case 0x24: {
            Mesh* m = FindMesh(mm, x, y, 0x40000, 0x10);
            if (m) fn_801CA300(m);
            break;
        }
        case 0x21: {
            Mesh* m = FindMesh(mm, x, y, 0x1000, 0);
            if (m) {
                fn_801CA4FC(m, 0);
                m = FindNear(mm, x, y, 0x800, 0);
                if (m) {
                    int n = fn_80135C44(mm, m, buf, 0);
                    Mesh** p = buf;
                    for (int k = 0; k < n; k++) {
                        fn_801CA444(*p, 0);
                        p++;
                    }
                }
            }
            break;
        }
        case 0x22: {
            Mesh* m = FindMesh(mm, x, y, 0x800, 0x10);
            if (m) {
                int n = fn_80135C44(mm, m, buf, 0);
                Mesh** p = buf;
                for (int k = 0; k < n; k++) {
                    fn_801CA444(*p, 0);
                    p++;
                }
            }
            break;
        }
        case 0x23: {
            Mesh* m = FindMesh(mm, x, y, 0x200, 0x10);
            if (m) fn_801CA300(m);
            break;
        }
        case 0x25: {
            Mesh* m = FindMesh(mm, x, y, 0x800, 0x20000);
            if (m) {
                fn_801CA3E4(m, 0);
                m = FindMesh(mm, x, y, 0x20000, 0);
                if (m) {
                    fn_801CA300(m);
                    fn_801CA3E4(m, 1);
                }
            }
            break;
        }
        case 0x26: {
            Mesh* m = FindMesh(mm, x, y, 0x800, 0x10);
            if (m) fn_801CA444(m, 0);
            break;
        }
        case 0x27: {
            Mesh* m = FindMesh(mm, x, y, 0x10000, 0);
            if (m) fn_801CA444(m, 0);
            break;
        }
        case 0x28: {
            Mesh* m = FindMesh(mm, x, y, 0x200, 0x10);
            if (m) fn_801CA300(m);
            break;
        }
        case 0x29: {
            Mesh* m = FindMesh(mm, x, y, 0x80000, 0x10);
            if (m) fn_801CA3E4(m, 0);
            break;
        }
        case 6: {
            Mesh* m = FindMesh(mm, x, y, 0x10000000, 0x10);
            if (m) {
                fn_801CA33C(m, 0xFF, 0);
                MeshSound* s = FindSound(mm, m);
                if (s) fn_80272624(s, 1.0f);
            }
            break;
        }
        case 0x12: {
            int n = fn_8013599C(mm, x, y, 0x1004200, 0x10, buf);
            Mesh** p = buf;
            for (int k = 0; k < n; k++) {
                fn_801CA3E4(*p, 0);
                p++;
            }
            break;
        }
        case 0x13: {
            Mesh* m = FindMesh(mm, x, y, 0x40000000, 0x10);
            if (m) fn_801CA3E4(m, 1);
            break;
        }
        }
    }
    fn_801379F8(mm, 1);
    fn_80114D00(lbl_803EC898);
    fn_8013A638(mm);
    fn_8012D908();
    for (int j = 0; j < fn_800660E8(&lbl_803CB770); j++) {
        fn_80065E4C(&lbl_803CB770.traps[j], 0);
    }
}
}
