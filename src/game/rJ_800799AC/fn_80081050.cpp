#include "game/rJ_800799AC/proc_bss.h"

extern "C" {

Proc* fn_800831C4(void);
void fn_80085F0C(Proc* p);
void fn_80081250(Proc* p);
void fn_8008125C(Proc* p);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80380F90[8];
extern ProcCmd lbl_80380FB0[];
#else
int fn_80085FC4(Proc* p);
int fn_80086764(Proc* p);
int fn_80086784(Proc* p);
int fn_800867A4(Proc* p);
int fn_800867C0(Proc* p);
int fn_800867DC(Proc* p);
int fn_800867F8(Proc* p);
int fn_80086818(Proc* p);
int fn_8008707C(Proc* p);
int fn_80087858(Proc* p);
int fn_80087870(Proc* p);
int fn_800878AC(Proc* p);
int fn_800878CC(Proc* p);
int fn_80087928(Proc* p);
int fn_800879A0(Proc* p);
int fn_800879C0(Proc* p);
int fn_800879F8(Proc* p);
int fn_80087AA0(Proc* p);
int fn_80087B48(Proc* p);
int fn_80087B60(Proc* p);
int fn_80087B9C(Proc* p);
int fn_80087BF4(Proc* p);
int fn_80087C4C(Proc* p);
int fn_80087C70(Proc* p);
int fn_80087C94(Proc* p);
int fn_80087CB0(Proc* p);
int fn_80087CD8(Proc* p);
int fn_80087CF4(Proc* p);
int fn_80087D14(Proc* p);
int fn_80087D5C(Proc* p);
int fn_80087DCC(Proc* p);
int fn_80087E1C(Proc* p);
int fn_80087F78(Proc* p);
int fn_80088738(Proc* p);
int fn_800887F8(Proc* p);
int fn_80088800(Proc* p);
int fn_80088838(Proc* p);
int fn_80088948(Proc* p);
int fn_800891E4(Proc* p);
int fn_800892F4(Proc* p);
int fn_80089314(Proc* p);

#pragma pool_strings off /* the name is an object of its own, before the pool of the functions */
#pragma readonly_strings on
/* Process that ends after a number of frames; fn_80081280 starts it. The commands are in the table below. */
void* lbl_80380F90[8] = {
    (void*)0x2003, (void*)"E_BindFrame",
    (void*)0x100A,                     /* go on in the next frame */
    (void*)0x200F, (void*)fn_80081250, /* frames = 0 */
    (void*)0x201A, (void*)fn_8008125C, /* count the frames up to the number given to fn_80081280 */
    0,
};
#pragma pool_strings on

/* Table 0 of the script commands. A command word holds the index in the table in bits 0-7, the table in bits 8-10, the
 * length of the command in words in bits 12-15 and the argument n in bits 16-31. The operands follow it: a function f,
 * the script of another class of processes, a name. The functions are in fn_8008580C.cpp and in the files that inline
 * Proc_End. */
ProcCmd lbl_80380FB0[41] = {
    fn_80085FC4, /* 0x0000 end this process */
    fn_80086764, /* 0x1001 label n; stores n as the mark of the process */
    fn_80086784, /* 0x1002 set the layer to n */
    fn_800867A4, /* 0x2003 name: name of the process */
    fn_800867C0, /* 0x2004 f: call f when the process ends */
    fn_800867DC, /* 0x2005 f: call f every frame, after the script */
    fn_800867F8, /* 0x1006 do not run while the parent is blocked */
    fn_80086818, /* 0x1007 end this process if there is another one of its class */
    fn_8008707C, /* 0x1008 end another process of its class */
    fn_80087858, /* 0x1009 nothing */
    fn_80087870, /* 0x100A wait n frames; 0: go on in the next frame */
    fn_800878AC, /* 0x100B wait until fn_80083B78 is called for the process */
    fn_800878CC, /* 0x100C goto label n */
    fn_80087928, /* 0x100D count the counter (0x101B) down to 0, then goto label n */
    fn_800879A0, /* 0x200E script: go on with the script of another class */
    fn_800879C0, /* 0x200F f: call f */
    fn_800879F8, /* 0x2010 f: goto label n if f returns other than 0 */
    fn_80087AA0, /* 0x2011 f: goto label n if f returns 0 */
    fn_80087B48, /* 0x2012 f: call f; if it returns 0, go on in the next frame */
    fn_80087B60, /* 0x2013 f: the same if it returns other than 0 */
    fn_80087B9C, /* 0x2014 f: call f every frame while it returns other than 0 */
    fn_80087BF4, /* 0x2015 f: call f every frame while it returns 0 */
    fn_80087C4C, /* 0x2016 f: as 0x2012, f also gets n */
    fn_80087C70, /* 0x3017 f arg: as 0x2012, f also gets the halves of arg; it calls arg instead of f */
    fn_80087C94, /* 0x3018 f arg: as 0x2012, f also gets arg */
    fn_80087CB0, /* 0x3019 f arg: as 0x2012, f also gets arg and n */
    fn_80087CD8, /* 0x201A f: call f every frame until fn_80083B78 is called for the process */
    fn_80087CF4, /* 0x101B set the counter to n */
    fn_80087D14, /* 0x201C script: create a child */
    fn_80087D5C, /* 0x201D script: create a child and wait for its end */
    fn_80087DCC, /* 0x201E script: create a process in tree n */
    fn_80087E1C, /* 0x201F script: wait while a process of the class exists */
    fn_80087F78, /* 0x2020 script: end all processes of the class */
    fn_80088738, /* 0x2021 script: end the waiting of all processes of the class */
    fn_800887F8, /* 0x1022 wait for ever */
    fn_80088800, /* 0x1023 do not block the parent any more */
    fn_80088838, /* 0x2024 name: wait while a process with the name exists */
    fn_80088948, /* 0x2025 name: end the process */
    fn_800891E4, /* 0x2026 name: end the waiting of the process */
    fn_800892F4, /* 0x1027 the process may be killed when none is free */
    fn_80089314, /* 0x1028 wait n milliseconds */
};
#endif
#pragma pool_strings on
#pragma readonly_strings on /* the string pool is .rodata */

/* Proc_InitSystem */
void fn_80080F18(void) {
    Proc* p = lbl_803D9A58;
    Proc** s = lbl_803E4A58;
    int i;
    for (i = 0; i < 0x100; i++, p++, s++) {
        p->script = 0;
        p->cur = 0;
        p->onEnd = 0;
        p->onIdle = 0;
        p->loop = 0;
        p->name = 0;
        p->parent = 0;
        p->child = 0;
        p->next = 0;
        p->prev = 0;
        p->sleep = -1;
        p->mark = 0xFF;
        p->layer = 0;
        p->flags = 3;
        p->lockCnt = 0;
        p->pause = 0;
        *s = p;
    }
    lbl_803E4A58[0x100] = 0;
    lbl_804CB5C8 = lbl_803E4A58;
    lbl_803E4EA8[0] = 0;
    lbl_803E4EA8[1] = 0;
    lbl_803E4EA8[2] = 0;
    lbl_803E4EA8[3] = 0;
    lbl_803E4EA8[4] = 0;
    lbl_803E4EA8[5] = 0;
    lbl_803E4EA8[6] = 0;
    lbl_803E4EA8[7] = 0;
    lbl_803E4EA8[0] = lbl_80380FB0;
    for (i = 0; i < 10; i++) {
        lbl_803E4E60[i] = 0;
    }
}

/* Proc_Create */
Proc* fn_80081050(void* script, Proc* parent) {
    Lock* lock;
    Proc* p = fn_800831C4();
    p->script = (u32*)script;
    p->cur = (u32*)script;
    p->onEnd = 0;
    p->onIdle = 0;
    p->loop = 0;
    p->name = "Unknown";
    p->parent = 0;
    p->child = 0;
    p->next = 0;
    p->prev = 0;
    p->sleep = -1;
    p->mark = 0xFF;
    p->flags = 0x10;
    p->lockCnt = 0;
    p->pause = 0;
    if ((u32)parent < 10) {
        lock = &sProcLock;
        p->layer = 0;
        lock->lock();
        if (lbl_803E4E60[(u32)parent] != 0) {
            lbl_803E4E60[(u32)parent]->next = p;
            p->prev = lbl_803E4E60[(u32)parent];
        }
        p->parent = parent;
        lbl_803E4E60[(u32)parent] = p;
        lock->unlock();
    } else {
        p->layer = parent->layer;
        if (parent->child != 0) {
            parent->child->next = p;
            p->prev = parent->child;
        }
        parent->child = p;
        p->parent = parent;
    }
    fn_80085F0C(p);
    p->flags &= ~0x10;
    return p;
}

/* Proc_CreateBlocking */
Proc* fn_80081194(void* script, Proc* parent) {
    Proc* p = fn_80081050(script, parent);
    if (p->script == 0) {
        return 0;
    }
    p->flags |= PROC_BLOCKING;
    p->parent->lockCnt++;
    return p;
}

Proc* fn_800811E4(void* script, Proc* parent) {
    if (parent == 0) {
        parent = (Proc*)3;
    }
    if ((int)parent < 0) {
        return fn_80081194(script, parent);
    }
    return fn_80081050(script, parent);
}

void fn_80081250(Proc* p) {
    *(int*)((u8*)p + 0x60) = 0;
}

void fn_8008125C(Proc* p) {
    int n = *(int*)((u8*)p + 0x60) + 1;
    *(int*)((u8*)p + 0x60) = n;
    if (n >= *(int*)((u8*)p + 0x64)) {
        p->loop = 0;
    }
}

void fn_80081280(int v, Proc* parent) {
    if (parent == 0) {
        parent = (Proc*)3;
    }
    Proc* p;
    if ((int)parent < 0) {
        p = fn_80081194(lbl_80380F90, parent);
    } else {
        p = fn_80081050(lbl_80380F90, parent);
    }
    *(int*)((u8*)p + 0x64) = v;
}

/* The three teardown walkers below recurse over prev and child. The compiler
 * auto-inlined each into itself to a fixed depth. */
#pragma push
#pragma inline_depth(3)
/* Proc_MarkEnded */
void fn_8008130C(Proc* p) {
    if (p->prev != 0) {
        fn_8008130C(p->prev);
    }
    if (p->child != 0) {
        fn_8008130C(p->child);
    }
    p->flags |= PROC_ENDED;
}
#pragma pop

#pragma use_lmw_stmw on
#pragma push
#pragma inline_depth(2)
/* Proc_Free */
void fn_800815A8(Proc* p) {
    int lvl = OSDisableInterrupts();
    if (p->prev != 0) {
        fn_800815A8(p->prev);
    }
    if (p->child != 0) {
        fn_800815A8(p->child);
    }
    if (!(p->flags & PROC_FREED)) {
        p->flags |= PROC_FREED;
        sProcLock.lock();
        *--lbl_804CB5C8 = p;
        sProcLock.unlock();
        OSRestoreInterrupts(lvl);
    }
}
#pragma pop
#pragma use_lmw_stmw off

#pragma push
#pragma inline_depth(1)
/* Proc_RunEndCallbacks */
void fn_80081948(Proc* p) {
    if (p->prev != 0) {
        fn_80081948(p->prev);
    }
    if (p->child != 0) {
        fn_80081948(p->child);
    }
    if (p->onEnd != 0) {
        p->onEnd(p);
    }
    p->script = 0;
    p->loop = 0;
    if (p->flags & PROC_BLOCKING) {
        p->parent->lockCnt--;
    }
}
#pragma pop

}
