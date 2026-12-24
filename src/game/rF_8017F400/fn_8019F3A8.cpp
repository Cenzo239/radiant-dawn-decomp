/* fn_8019F3A8: gives a slot of the save file menu fixed contents.
   Lever (in SaveSlot::setExample): a dead first `kind = 0;` right after the memset creates the zero constant before the
   one, which puts 0 in r31 and the slot pointer in r30 like the original (the dead store itself is removed). */
#include "game/rF_8017F400/u_801945C0.h"

extern "C" {

void fn_8019F3A8(SaveSlot* e, int i)
{
    e->setExample(i);
}

}
