/* video.cpp: screen adjust menu teardown. Names guessed. */
#include "game/rJ_800799AC/vi_adjust.h"

struct Obj { virtual ~Obj(); };
struct AdjMenu : AdjProc {
    Obj* o44; /* the sprites that fn_8008D058 makes */
    Obj* o48;
    Obj* o4c;
    Obj* o50;
    Obj* o54;
    Obj* o58;
    ~AdjMenu() {
        delete o4c;
        delete o50;
        delete o44;
        delete o48;
        delete o54;
        delete o58;
    }
};

extern "C" {
void fn_801795E8(void*, int);
void fn_80006A2C(void**);

void fn_8008CF20(AdjProc* p) {
    int i;
    for (i = 0; i < 3; i++) {
        fn_801795E8(p->arrow[i], 1);
    }
    if (p->img) {
        fn_80006A2C(&p->img);
    }
    ((AdjMenu*)p)->~AdjMenu();
}
}
