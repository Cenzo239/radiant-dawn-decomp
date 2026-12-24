/* The small functions that follow the code of the sound room (0x8026FBC8..0x8026FC38) and of the epilogue
   (0x802723C4..0x8027247C). */
#include "game/rN_8025EEF0/types.h"

#pragma use_lmw_stmw on

extern "C" {

void* fn_80081194(void* cls, void* parent);
void fn_80078E24(void* p);
void fn_80079210(void* p);
void fn_80179710(void* p, int a);

extern u8 lbl_80392648[];

void* fn_8026FBC8(void* p, int del) {
    if (p != 0) {
        fn_80179710(p, 0);
        if (del > 0) {
            fn_80078E24(p);
        }
    }
    return p;
}

int fn_8026FC20(void) { return 0; }
int fn_8026FC28(void) { return 1; }
int fn_8026FC30(void) { return 0; }

void* fn_802723C4(void* p, int del) {
    if (p != 0) {
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

struct ConvRoom {
    u8 pad[0x30];
    int m30, m34, m38, m3C, m40, m44, m48, m4C, m50, m54, m58, m5C, m60, m64, m68, m6C;
};

void fn_80272404(void* parent) {
    ConvRoom* r = (ConvRoom*)fn_80081194(lbl_80392648, parent);
    if (r != 0) {
        r->m30 = 0;
        r->m34 = 0;
        r->m38 = 0;
        r->m3C = 0;
        r->m40 = 0;
        r->m44 = 0;
        r->m48 = 0;
        r->m50 = 0;
        r->m58 = 0;
        r->m60 = 0;
        r->m68 = 0;
        r->m4C = 0;
        r->m54 = 0;
        r->m5C = 0;
        r->m64 = 0;
        r->m6C = 0;
    }
}

}
