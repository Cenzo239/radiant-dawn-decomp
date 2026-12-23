/* Map model: collects connected meshes (proposed name: MapModel_CollectMeshes). */
#include "game/rL_80133EB4/map3d.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

extern int fn_801CA274(Mesh* m, int x, int y); /* does the mesh cover the tile? */

/* Same lookup as fn_80135800: last mesh at (x, y) with every flag of `need` and none of `reject`. */
static inline Mesh* FindMesh(MapModel* mm, int x, int y, u32 need, u32 reject) {
    Mesh* m;
    int i;
    for (i = mm->nMesh - 1; i >= 0; i--) {
        m = MeshAt(mm, i);
        if ((m->group->flags & reject) == 0 && (need == 0 || need == (need & m->group->flags)) && fn_801CA274(m, x, y)) {
            return m;
        }
    }
    return 0;
}

/* Adds `m` to `list` and, through the middle of each of its four sides, every mesh next to it that has the
 * same group flags and bit 0x200000. Returns the new number of entries. */
int fn_80135C44(MapModel* mm, Mesh* m, Mesh** list, int n) {
    u32 need;
    int i;
    int x;
    int y;

    if (m == 0) return n;
    for (i = 0; i < n; i++) {
        if (list[i] == m) return n;
    }
    list[n++] = m;
    need = m->group->flags | 0x200000;

    x = m->x0 - 1;
    y = (m->y0 + m->y1) / 2;
    n = fn_80135C44(mm, FindMesh(mm, x, y, need, 0x10), list, n);

    x = m->x1 + 1;
    y = (m->y0 + m->y1) / 2;
    n = fn_80135C44(mm, FindMesh(mm, x, y, need, 0x10), list, n);

    x = (m->x0 + m->x1) / 2;
    y = m->y0 - 1;
    n = fn_80135C44(mm, FindMesh(mm, x, y, need, 0x10), list, n);

    x = (m->x0 + m->x1) / 2;
    y = m->y1 + 1;
    n = fn_80135C44(mm, FindMesh(mm, x, y, need, 0x10), list, n);
    return n;
}

} /* extern "C" */
