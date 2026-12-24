#include "game/rC2_8005259C/decls.h"
#pragma use_lmw_stmw on

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* The global game state, a file variable of the original: this file has its methods and its static initialiser
 * (auto/80060000/fn_80063BB8.c). The rest of the game reaches it by name. */
GameData lbl_803CAB38;
#endif

/* Start of a chapter for the game state itself */
extern "C" void fn_80061098(void) {
    fn_80060D68(&lbl_803CAB38);
}

extern "C" void fn_800610A4(GameData* g) {
    g->t_a8 = 0;
    lbl_803CAB38.b9d = 0;
    lbl_803CAB38.b91 = 0;
    g->w104[0] = 0;
    g->w104[1] = 0;
    g->w104[2] = 0;
    g->w104[3] = 0;
    g->w104[4] = 0;
    g->w104[5] = 0;
    g->w104[6] = 0;
    g->w104[7] = 0;
    g->w104[8] = 0;
    g->w104[9] = 0;
    g->w104[10] = 0;
    g->w104[11] = 0;
}
