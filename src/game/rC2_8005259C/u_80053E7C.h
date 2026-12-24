#ifndef RC2_U_80053E7C_H
#define RC2_U_80053E7C_H
/* Shared data and callbacks of the original file 80053E7C-800577BC: what happens to the units at the start of a turn
 * (scripts E_RoundBeast, E_RoundHP, E_RoundCond, E_Bless, E_RoundEquipRodCond) and the attacks that hit every unit in
 * reach (E_STONE, E_WHOLEATK, E_WHOLECONDATK). They work through a list of units, one per round of their script:
 * lbl_803E7320, or the process's own list in E_Bless. Plain C types only: C files include this too.
 *
 * Words of a script: the low half is the opcode, the high half its argument. 2003 name of the process, 1001 label,
 * 100A wait a frame (or for the child processes), 100C goto, 200F call, 2012 call and wait a frame if it returns 0,
 * 2025 end the process of that name, 1206 wait for the camera (fn_80053CD4), 0 the end. */

#ifdef __cplusplus
extern "C" {
#endif

/* A visitor of map units (fn_800542D8): fn_800392FC calls it for the units on the four tiles around one, fn_80039990
 * for the partner of a unit. The class table has the usual two words in front; the second function, for tiles, is the
 * empty one of the base class. */
struct Unit2;
typedef struct UnitVisitorVt UnitVisitorVt;
typedef struct UnitVisitor {
    UnitVisitorVt* vt;
    struct Unit2* u;
} UnitVisitor;
struct UnitVisitorVt {
    void* rtti;
    int offset;
    void (*visitUnit)(UnitVisitor* v, struct Unit2* u);
    void (*visitTile)(void);
};
extern UnitVisitorVt lbl_8037E0F8;
void fn_8005628C(UnitVisitor* v, struct Unit2* b);
void fn_8003CA1C(void);

/* .sdata 0x804CA340-0x804CA348: where the two instances of the quicksort look for their pivot next, -4 to 4
 * (fn_80056338.cpp). After them comes the zero of fn_80055A64. */
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern int lbl_804CA340;
extern int lbl_804CA344;
#else
int lbl_804CA340 = -4; /* fn_80056338 */
int lbl_804CA344 = -4; /* fn_80056B70 */

/* The steps that more than one script calls, with the process as argument */
void fn_80053E7C(void* proc); /* camera to the current unit of the list; goto 0x63 after the last one */
void fn_80053F34(void);       /* on to the next unit, or to the end of the list if the game or the chapter is over */
int fn_80053DBC(int proc);    /* sets down the unit that a fallen one carried */
void fn_80054B7C(void);       /* counts a fallen unit */
void fn_80053A7C(void);       /* clears lbl_804CB56C */
void fn_80113370(void);       /* the map's grid again */
int fn_8009FB28(void* proc);  /* map events of the kinds 7, 2 and 1 */
int fn_8009F1A8(void* proc);
int fn_8009EEEC(void* proc);
int fn_800A1D40(void); /* game over */
#endif

#ifdef __cplusplus
}
#endif
#endif
