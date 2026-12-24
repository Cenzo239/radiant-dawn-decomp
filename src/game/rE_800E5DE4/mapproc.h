#ifndef RE_800E5DE4_MAPPROC_H
#define RE_800E5DE4_MAPPROC_H

/* Process scripts of the map-unit effect processes: command words, each followed by its argument if it takes one
 * (guessed: 0x2003 name, 0x2004 end callback, 0x200F call, 0x2014 wait until, 0x201A call every frame, 0 end).
 * With the jump tables between them they are the .data block 0x80385050-0x803856A0. They are defined in
 * fn_800FC5D8.c, fn_800FCA40.c, fn_800FD7F0.cpp, fn_801021D8.c and fn_80104248.c, at the place among the functions
 * that gives the original order of the jump tables and of the read-only data (script names, vector constants).
 * fn_80104ABC.cpp and fn_80104C2C.cpp must not include this header: see the stand-ins there. */
#ifdef __cplusplus
extern "C" {
#endif
extern void* lbl_80385050[8];  /* E_MuBlend */
extern void* lbl_80385070[8];  /* E_MuTransfer */
extern void* lbl_80385090[8];  /* E_MuFlag */
extern void* lbl_803850B0[6];  /* E_MuFoot */
extern void* lbl_803850C8[12]; /* E_MuRotate */
extern void* lbl_803850F8[10]; /* E_MuQuake (symbols.txt: lbl_803850C8+0x30) */
extern void* lbl_80385120[10]; /* E_MuFlash */
extern void* lbl_80385148[10]; /* E_MuColorChange */
extern void* lbl_80385170[10]; /* E_MuBounce (symbols.txt: lbl_80385148+0x28) */
extern void* lbl_80385198[12]; /* E_MuThrow */
extern void* lbl_803851C8[10]; /* E_MuTrace */
extern void* lbl_803851F0[18]; /* E_UnitAway */
extern void* lbl_80385290[44]; /* E_MuWalk */
extern void* lbl_8038536C[13]; /* E_MuPush */
extern void* lbl_803853A0[18]; /* E_MuTackle */
extern void* lbl_803853E8[13]; /* E_MuRescue */
extern void* lbl_8038541C[13]; /* E_MuDropOff */
extern void* lbl_80385450[13]; /* E_MuSend */
extern void* lbl_80385484[19]; /* E_MuWarp */
extern void* lbl_803854D0[18]; /* E_MuTransform */
extern void* lbl_80385518[23]; /* E__MuDead */
extern void* lbl_803855CC[43]; /* E_MuClimb */
extern void* lbl_80385678[10]; /* E_MuAnim */

/* Their callbacks that C++ files define: declared here at global scope, where the scripts are defined (the merged
 * source of the link unit puts each C++ file into a namespace). */
struct Mv; /* the walking process, fn_800FD7F0.cpp */
void fn_800FC270(void*);
void fn_800FC5D8(void*);
void fn_800FC7D0(void*);
void fn_800FCDD8(void*);
void fn_800FCEE4(void*);
void fn_800FDBDC(struct Mv*);
void fn_800FDCBC(struct Mv*);
int fn_800FDD30(struct Mv*);
void fn_800FDDE8(struct Mv*);
void fn_800FDFFC(struct Mv*);
void fn_800FE7EC(struct Mv*);
void fn_800FED4C(struct Mv*);
void fn_800FEEF0(struct Mv*);
void fn_800FF05C(struct Mv*);
void fn_800FF170(struct Mv*);
void fn_800FF420(struct Mv*);
void fn_800FF8C0(struct Mv*);
void fn_80100760(void*);
void fn_80100C70(void*);
void fn_80101B50(void*);
void fn_80101E38(void*);
void fn_80102300(void*);
void fn_80102438(void*);
void fn_8010258C(void*);
void fn_801026F4(void*);
void fn_80102714(void*);
void fn_80102858(void*);
void fn_80103D80(void*);
void fn_8010403C(void*);
void fn_8010436C(void*);
int fn_8014852C(void); /* (of another link unit) */
#ifdef __cplusplus
}
#endif

#endif
