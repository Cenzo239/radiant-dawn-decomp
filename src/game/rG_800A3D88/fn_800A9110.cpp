#include "game/rG_800A3D88/types.h"

// Lens flare process of the sky model; fn_800A8CC0.cpp has its setup and its drawing (Fl there is LensProc here).
extern "C" {

void fn_800A8CC0(void*);
void fn_80079474(void*);
void* fn_80081050(void*, void*);

struct FVec {
    f32 x, y, z;
};

struct LensProc {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    FVec m34;
    void* m40;
    void* m44;
    void* m48;
    u8 m4c;
};

void fn_800A9110(LensProc* p) {
    FVec v;
    *(u32*)&v.x = 0;
    *(u32*)&v.y = 0;
    *(u32*)&v.z = 0;
    p->m44 = NULL;
    p->m30 = 1;
    p->m40 = NULL;
    p->m48 = NULL;
    p->m34 = v;
    p->m4c = 0;
}

void fn_800A915C(void* p) {
    fn_800A8CC0(p);
}

void fn_800A9160(LensProc* p) {
    p->m30 = 0;
    if (p->m48 != NULL) {
        fn_80079474(p->m48);
        p->m48 = NULL;
    }
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern u8 lbl_80382188[];
#else
#pragma push
#pragma pool_strings off /* the name of the process is an object of its own */
#pragma readonly_strings on
/* Its script. Command words: rJ_800799AC/NOTES.md, "Script format". */
void* lbl_80382188[9] = {
    (void*)0x2003, (void*)"E_BLensActor",
    (void*)0x200F, (void*)fn_800A9110, /* no elements yet */
    (void*)0x2004, (void*)fn_800A9160, /* when it ends: frees the elements */
    (void*)0x201A, (void*)fn_800A915C, /* every frame: draws them */
    0,
};
#pragma pop
#endif

void* fn_800A91B0(void* parent) {
    return fn_80081050(lbl_80382188, parent);
}

} // extern "C"
