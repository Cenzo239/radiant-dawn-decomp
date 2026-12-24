/* Job and person records: names, conversation message ids and small accessors, 80118F48..8011936C. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the string pool of the file is .rodata (lbl_80368768) */

extern "C" {

extern char* fn_800D0864(void*);
extern void* fn_800C3FD0(void*);
extern char* strcpy(char*, const char*);
extern char* strchr(const char*, int);
extern char* fn_80291110(char*, const char*);
extern void* fn_80077064(void*);

struct PairE {
    u8 a, b;
};

/* A job (0x11C bytes) or a person: +0 is its id string, "JID_..." or "PID_...". */
#if TARGET_PC
/* host: the job struct keeps the Wii layout; pointer slots are 32-bit window offsets */
struct Pair {
    FE10_P32(u8) unk0;
    u8 pad4[4];
    FE10_P32(void) unk8;
    FE10_P32(void) unkC;
    FE10_P32(void) unk10;
    FE10_P32(void) unk14;
    FE10_P32(void) unk18;
};
#else
struct Pair {
    u8* unk0;
    u8 pad4[4];
    void* unk8;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
};
#endif

struct Sub {
    u8 pad0[0xE8];
    u8 c[4];
    u8 padEC[5];
    PairE e[2];
};

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern char lbl_80412AD8[0x40];
#else
char lbl_80412AD8[0x40]; /* the message id built last (fn_80118FB4..fn_801190C8 return it) */
#endif

char* fn_80118F48(Pair* p) {
    if (p->unk8 == 0) {
        return (char*)"\xD9\xCB\xDE\xC5\xBC"; /* "no reading", half-width */
    } else {
        return fn_800D0864(p->unk8);
    }
}

char* fn_80118F68(Pair* p) {
    if (p->unkC == 0) {
        return (char*)"\x82\xCA\x82\xE9\x82\xDB"; /* "nurupo" (null pointer) */
    } else {
        return fn_800D0864(p->unkC);
    }
}

void* fn_80118F8C(Pair* p) {
    return *(void**)((u8*)fn_800C3FD0(p->unk10) + 4);
}

#if !TARGET_PC
/* The next ten strings of the pool (0x0D-0x2C) have no user in the DOL: the link dropped the functions that had
   them, between fn_80118F68 and here (one-character marks, probably of the job types, and "in preparation"). This
   dead helper (force_active off, dead-stripped; declared, so the TU generator keeps it) makes them in their order. */
void fe10_pool_order_80118FB4(const char** s);
#pragma push
#pragma force_active off
void fe10_pool_order_80118FB4(const char** s) {
    s[0] = "";
    s[1] = "\x8A\x5A";                 /* armour */
    s[2] = "\x94\x6E";                 /* horse */
    s[3] = "\x93\x56";                 /* sky */
    s[4] = "\x97\xB3";                 /* dragon */
    s[5] = "\x89\xD7";                 /* cargo */
    s[6] = "\x8F\x62";                 /* beast */
    s[7] = "\x97\xD8";                 /* scales */
    s[8] = "\x92\xB9";                 /* bird */
    s[9] = "\x8F\x80\x94\xF5\x92\x86"; /* in preparation */
}
#pragma pop
#endif

char* fn_80118FB4(Pair* p) {
    strcpy(lbl_80412AD8, "MDIE_");
    fn_80291110(lbl_80412AD8, (char*)p->unk0 + 4);
    return lbl_80412AD8;
}

char* fn_80119010(Pair* p) {
    strcpy(lbl_80412AD8, "MESC_");
    fn_80291110(lbl_80412AD8, (char*)p->unk0 + 4);
    return lbl_80412AD8;
}

char* fn_8011906C(Pair* p) {
    strcpy(lbl_80412AD8, "MTRI_");
    fn_80291110(lbl_80412AD8, (char*)p->unk0 + 4);
    return lbl_80412AD8;
}

#if !TARGET_PC
/* The same for the prefixes of two more message ids (0x3F, 0x45), probably from functions like the three above. */
void fe10_pool_order_801190C8(const char** s);
#pragma push
#pragma force_active off
void fe10_pool_order_801190C8(const char** s) {
    s[0] = "MBE0_";
    s[1] = "MBE1_";
}
#pragma pop
#endif

/* Support conversation of two persons: the ids in the order of their first four bytes, then the level. */
char* fn_801190C8(Pair* a, Pair* b, int kind) {
    u8* s1;
    u8* s2;
    strcpy(lbl_80412AD8, "MYELL_");
    s1 = a->unk0 + 4;
    s2 = b->unk0 + 4;
    if ((u32)((s1[0] << 24) + ((s8)s1[1] << 16) + ((s8)s1[2] << 8) + (s8)s1[3]) <
        (u32)((s2[0] << 24) + ((s8)s2[1] << 16) + ((s8)s2[2] << 8) + (s8)s2[3])) {
        fn_80291110(lbl_80412AD8, (char*)s1);
        fn_80291110(lbl_80412AD8, "_");
        fn_80291110(lbl_80412AD8, (char*)s2);
    } else {
        fn_80291110(lbl_80412AD8, (char*)s2);
        fn_80291110(lbl_80412AD8, "_");
        fn_80291110(lbl_80412AD8, (char*)s1);
    }
    switch (kind) {
    case 1:
        fn_80291110(lbl_80412AD8, "_C");
        break;
    case 2:
        fn_80291110(lbl_80412AD8, "_B");
        break;
    case 3:
        fn_80291110(lbl_80412AD8, "_A");
        break;
    }
    return lbl_80412AD8;
}

void fn_80119258(Sub* p, u8* c) {
    p->c[0] = c[0];
    p->c[1] = c[1];
    p->c[2] = c[2];
    p->c[3] = c[3];
}

char* fn_8011927C(char** p) {
    return strchr(*p, '_') + 1;
}

int fn_801192A8(Sub* p) {
    int r = 0;
    int i;
    for (i = 0; !r && i < 2; i++) {
        switch (p->e[i].a) {
        case 2:
        case 3:
        case 4:
            r = 1;
        }
    }
    return r;
}

void fn_801192F0(Pair* p) {
    if (p->unk10) {
        p->unk10 = fn_80077064(p->unk10);
    }
    if (p->unk14) {
        p->unk14 = fn_80077064(p->unk14);
    }
    if (p->unk18) {
        p->unk18 = fn_80077064(p->unk18);
    }
}

void fn_80119358(Sub* p, int i, u8 a, u8 b) {
    p->e[i].a = a;
    p->e[i].b = b;
}

}
