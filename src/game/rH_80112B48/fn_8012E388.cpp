/* A person kept in a unit (Unit+0x2FC) and the search of its unit, 8012E388..8012E3AC (split from fn_8012D280.cpp: other TU). */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

struct UnitExt {
    u8 pad0[0x2FC];
    void* p2FC;
};

void fn_8012E388(UnitExt* u, void* p) {
    u->p2FC = p;
}

void* fn_8012E390(UnitExt* u) {
    return u->p2FC;
}

void fn_8012E398(UnitExt* u, Unit* v) {
    u->p2FC = v->person;
}

extern Unit* fn_8012CECC(void*);

Unit* fn_8012E3A4(UnitExt* u) {
    return fn_8012CECC(u->p2FC);
}

}
