#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct Probe { u8 pad[0x30]; void* a; } Probe;

#ifndef RE_800E5DE4_MAPPROC_H
/* The process scripts of mapproc.h live in one data block at lbl_80385050. The original addresses all of them off one
 * base register (addi rN, rBase, 0x0), which only objects defined in the same source give. In the merged source of
 * the link unit mapproc.h comes first and these functions use the scripts themselves; this file alone has stand-ins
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
static void* lbl_80385290[86];
static void* lbl_803853E8[13];
static void* lbl_8038541C[13];
static void* lbl_80385450[50];
static void* lbl_80385518[45];
static void* lbl_803855CC[43];
static void* lbl_80385678[20];
#endif

extern "C" {
extern void* fn_800893E4(void*, void*, Probe*);
extern void fn_80104A70(void* a, void* b);
extern void* fn_80083B84(void*);
extern void fn_800846BC(void*);

static inline void Stop(void* cls, void* u) {
    Probe s;
    s.a = u;
    fn_800893E4(cls, fn_80104A70, &s);
}
void fn_80104ABC(void* u) {
    Stop(lbl_80385050, u);
    Stop(lbl_80385070, u);
    Stop(lbl_803850C8, u);
    Stop(lbl_803850F8, u);
    Stop(lbl_80385120, u);
    Stop(lbl_80385170, u);
    Stop(lbl_80385148, u);
    Stop(lbl_80385090, u);
    Stop(lbl_803850B0, u);
    Stop(lbl_803851C8, u);
    Stop(lbl_80385518, u);
    Stop(lbl_80385198, u);
    Stop(lbl_803855CC, u);
    Stop(lbl_80385678, u);
    Stop(lbl_80385290, u);
}
int fn_80104F18(void) {
    if (fn_80083B84(lbl_80385050)) return 1;
    if (fn_80083B84(lbl_80385070)) return 1;
    if (fn_80083B84(lbl_803850C8)) return 1;
    if (fn_80083B84(lbl_803850F8)) return 1;
    if (fn_80083B84(lbl_80385120)) return 1;
    if (fn_80083B84(lbl_80385170)) return 1;
    if (fn_80083B84(lbl_80385148)) return 1;
    if (fn_80083B84(lbl_80385518)) return 1;
    if (fn_80083B84(lbl_803855CC)) return 1;
    if (fn_80083B84(lbl_80385678)) return 1;
    if (fn_80083B84(lbl_80385198)) return 1;
    if (fn_80083B84(lbl_80385290)) return 1;
    if (fn_80083B84(lbl_803853E8)) return 1;
    if (fn_80083B84(lbl_8038541C)) return 1;
    return fn_80083B84(lbl_80385450) != 0;
}
void fn_801050A8(void) {
    fn_800846BC(lbl_80385050);
    fn_800846BC(lbl_80385070);
    fn_800846BC(lbl_803850C8);
    fn_800846BC(lbl_803850F8);
    fn_800846BC(lbl_80385120);
    fn_800846BC(lbl_80385170);
    fn_800846BC(lbl_80385148);
    fn_800846BC(lbl_80385518);
    fn_800846BC(lbl_803855CC);
    fn_800846BC(lbl_80385678);
    fn_800846BC(lbl_80385198);
    fn_800846BC(lbl_803851C8);
    fn_800846BC(lbl_80385290);
    fn_800846BC(lbl_803853E8);
    fn_800846BC(lbl_8038541C);
    fn_800846BC(lbl_80385450);
}
}
