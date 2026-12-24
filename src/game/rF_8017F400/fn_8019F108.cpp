/* fn_8019F108 (file menu window init): exact (round m6).
   Lever (in FMWin_Init): a dead first `w->mode = 0;` before `w->flags = 1;` creates the zero constant
   before the one, which puts 0 in r5 and 1 in r4 like the original (the dead store itself is removed). */
#include "game/rF_8017F400/types.h"
#include "game/rF_8017F400/fm_win.h"

extern "C" {

#pragma use_lmw_stmw on
void fn_8019F108(FMWin* w, int x4, int id)
{
    FMWin_Init(w, x4, id);
}
#pragma use_lmw_stmw off

}
