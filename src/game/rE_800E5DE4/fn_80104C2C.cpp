#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct Probe { u8 pad[0x30]; void* a; } Probe;

#ifndef RE_800E5DE4_MAPPROC_H
/* The process scripts of mapproc.h live in one data block at lbl_80385050. The original addresses all of them off one
 * base register (addi rN, rBase, 0x0), which only objects defined in the same source give. In the merged source of
 * the link unit mapproc.h comes first and fn_80104C2C uses the scripts themselves; this file alone has stand-ins
 * at the same offsets (the sizes include the jump tables between the scripts). */
static void* lbl_80385050[8];
static void* lbl_80385070[8];
static void* lbl_80385090[8];
static void* lbl_803850B0[6];
static void* lbl_803850C8[12];
static void* lbl_803850F8[10];
static void* lbl_80385120[10];
static void* lbl_80385148[10];
static void* lbl_80385170[10];
static void* lbl_80385198[12];
static void* lbl_803851C8[50];
static void* lbl_80385290[55];
static void* lbl_8038536C[13];
static void* lbl_803853A0[18];
static void* lbl_803853E8[13];
static void* lbl_8038541C[13];
static void* lbl_80385450[13];
static void* lbl_80385484[19];
static void* lbl_803854D0[18];
static void* lbl_80385518[45];
static void* lbl_803855CC[43];
static void* lbl_80385678[20];
#endif

extern "C" {
extern void* fn_800893E4(void*, void*, Probe*);
extern void fn_80104AA4(void* a, void* b);

static inline void* Has(void* cls, void* u) {
    Probe s;
    s.a = u;
    return fn_800893E4(cls, fn_80104AA4, &s);
}
u32 fn_80104C2C(void* u) {
    if (Has(lbl_80385050, u)) return 1;
    if (Has(lbl_80385070, u)) return 1;
    if (Has(lbl_803850C8, u)) return 1;
    if (Has(lbl_803850F8, u)) return 1;
    if (Has(lbl_80385120, u)) return 1;
    if (Has(lbl_80385170, u)) return 1;
    if (Has(lbl_80385148, u)) return 1;
    if (Has(lbl_80385518, u)) return 1;
    if (Has(lbl_80385198, u)) return 1;
    if (Has(lbl_803855CC, u)) return 1;
    if (Has(lbl_80385678, u)) return 1;
    if (Has(lbl_80385290, u)) return 1;
    if (Has(lbl_803853A0, u)) return 1;
    if (Has(lbl_8038536C, u)) return 1;
    if (Has(lbl_80385484, u)) return 1;
    if (Has(lbl_80385450, u)) return 1;
    if (Has(lbl_8038541C, u)) return 1;
    if (Has(lbl_803853E8, u)) return 1;
    return Has(lbl_803854D0, u) != 0;
}
}
