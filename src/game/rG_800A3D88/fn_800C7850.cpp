/* Round 20, exact (check_func.py --strict-references --symbol-map fn_800C7850.symbols.json: MATCH): fn_800C7850, fn_800C78FC, fn_800C79A0.
   Key fact: the face cache at lbl_803E7200 is four pooled file statics (facecache.h), not one struct. */
#include "game/rG_800A3D88/types.h"
#include "game/rG_800A3D88/facecache.h"

// The face resource cache (facecache.h) and the process that frees what nobody uses any more.

#pragma auto_inline off
#pragma readonly_strings on /* the name of the process is .rodata */
#pragma use_lmw_stmw off

extern "C" {

void* fn_80081050(void*, void*);
void fn_800C3E70(void*, char*);
void fn_80006A2C(void*);
void* fn_800C3FD0(void*);
void fn_800068EC(void*, char*, int);

void fn_800C78FC();
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80382918[6];
#else
/* Process script, run by rJ_800799AC/fn_8008580C.cpp: 0x2003 name, 0x1001 label (its argument, the upper half, is also
   the mark of the process), 0x201A call every frame, 0 end */
void* lbl_80382918[6] = {
    (void*)0x2003, (void*)"FaceResMan",
    (void*)0x54911001,
    (void*)0x201A, (void*)fn_800C78FC,
    0,
};
#endif

void* fn_800C7850() {
    for (int i = 0; i < 8; i++) {
        sRes[i] = NULL;
        sKey[i] = NULL;
        sDel[i] = 0;
        sRef[i] = 0;
    }
    return fn_80081050(lbl_80382918, (void*)2);
}

#pragma push
#pragma use_lmw_stmw on
void fn_800C78FC() {
    char buf[0x40];
    for (int i = 0; i < 8; i++) {
        if (sRes[i] != NULL && sRef[i] == 0) {
            if (--sDel[i] == 0) {
                fn_800C3E70(sKey[i], buf);
                fn_80006A2C(&sRes[i]);
                sKey[i] = NULL;
            }
        }
    }
}

void* fn_800C79A0(void* name) {
    char buf[0x40];
    void* k = fn_800C3FD0(name);
    void* r = NULL;
    for (int i = 0; i < 8; i++) {
        if (k == sKey[i]) {
            sRef[i]++;
            return sRes[i];
        }
    }
    for (int j = 0; j < 8; j++) {
        if (sRes[j] == NULL) {
            fn_800C3E70(k, buf);
            fn_800068EC(&sRes[j], buf, 0x2080);
            sRef[j] = 1;
            r = sRes[j];
            sKey[j] = k;
            break;
        }
    }
    return r;
}

#pragma pop
}
