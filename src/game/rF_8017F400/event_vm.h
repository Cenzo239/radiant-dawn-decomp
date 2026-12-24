#ifndef RF_8017F400_EVENT_VM_H
#define RF_8017F400_EVENT_VM_H

/* The machine that runs the functions of an event script (0x801D0A40..0x801D23AC; fn_801D0EC0 is the interpreter). It
 * only declares the type. C and C++ files share it: include it after the basic types. Names are guesses. */
typedef struct VM {
    int* stackBase; /* 0x00: allocated by fn_801D0B20, or the caller's (fn_801D0BAC) */
    int stackSize;  /* 0x04: in words */
    u8* fn;         /* 0x08: the running function; 0 = none */
    u8* pc;         /* 0x0C: 0 = the last function has returned */
    int globalsTop; /* 0x10: address of the global variables of the function's script */
    int* locals;    /* 0x14 */
    int* sp;        /* 0x18 */
    s8 halt;        /* 0x1C: stop after this instruction */
    s8 argc;        /* 0x1D: arguments pushed for the next call (fn_801D0C48, fn_801D0C68) */
    u8 s1E;         /* 0x1E, 0x1F: 1 and 0 before each call of a C function (fn_801D20D4) */
    s8 s1F;
    void* process;  /* 0x20: the process a C function has started (fn_800A04C8.cpp) */
} VM;

#endif
