/* fn_80222AD0: starts the animation that takes a skill off the unit's skill list (script lbl_8038FDC8, label 3), at the row
   of the skill. Class, field and local names are guesses. */
#include "game/rI_801DD7D4/types.h"
extern "C" {
void fn_80083DC4(void*, int);
void* fn_80081194(void*, void*);
struct It { u8 p[0x1c]; u8 x1c; u8 p2[2]; u8 x1f; u8 x20; };
struct Sl { It* x0; u8 x4; u8 x5; };
struct T2 { u8 p[0x5c]; u8* x5c; u8 p2[8]; s16 x68; };
struct C3 { u8 p[0x30]; T2* x30; u8 p2[4]; It* x38; };
#if TARGET_PC
extern void* lbl_8038FDC8[]; /* the port takes the data objects from the dtk split */
#else
void fn_80221FD8(void), fn_80222064(void), fn_802220C4(void), fn_80222114(void), fn_802221EC(void), fn_80222210(void);
void fn_8022227C(void), fn_80222308(void), fn_80222368(void), fn_80222440(void), fn_802224D0(void);

/* Process script that animates the skill list when the unit learns a skill (label 0, fn_80222A58) or drops one (label 3,
 * this file). A command word holds the opcode in bits 0-11, the length in words in bits 12-15 and an argument in the
 * upper half (format: rJ_800799AC/NOTES.md). Used here:
 *   0x2003 name                      0x1008 ends another process of this script
 *   0x2004 callback at the end       0x100A sleep
 *   0x1001 label                     0x200F call
 *   0x100C go to a label             0x201A call every frame until fn_80083B78 stops it
 *   0x2011 go to a label if the call returns zero */
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
void* lbl_8038FDC8[38] = {
    (void*)0x2003, (void*)"BaseUnitSkillListAnimProc",
    (void*)0x1008,
    (void*)0x100A,
    (void*)0x1001, /* learns a skill */
    (void*)0x2004, (void*)fn_802224D0, /* if the process ends before that, the unit still gets it */
    (void*)0x200F, (void*)fn_80222440,
    (void*)0x12011, (void*)fn_802220C4, /* the new row is the last one */
    (void*)0x21001,
    (void*)0x201A, (void*)fn_80222368, /* the rows below make room */
    (void*)0x11001,
    (void*)0x200F, (void*)fn_80222308,
    (void*)0x201A, (void*)fn_8022227C, /* the new row appears */
    (void*)0x6100C,
    (void*)0x31001, /* drops a skill */
    (void*)0x2004, (void*)fn_80222210,
    (void*)0x200F, (void*)fn_802221EC,
    (void*)0x41001,
    (void*)0x201A, (void*)fn_80222114, /* the row disappears */
    (void*)0x62011, (void*)fn_802220C4,
    (void*)0x51001,
    (void*)0x200F, (void*)fn_80222064,
    (void*)0x201A, (void*)fn_80221FD8, /* the rows below move up */
    (void*)0x6100C,
    (void*)0x61001,
    0,
};
#pragma pop
#endif
void fn_80222AD0(T2* o, It* t, void* p2) {
    C3* c = (C3*)fn_80081194(lbl_8038FDC8, p2);
        int off;
    It* q;
    Sl* s;
    int j;
    int i;
    j = 0;
    i = 0;
    off = 0;
    for (; i < 18; i++) {
        s = (Sl*)(o->x5c + 0x12c + off);
        if (s && (q = s->x0) != 0 && q->x1f) {
            if (t->x1c == q->x1c) {
                o->x68 = j;
                break;
            }
            j++;
        }
        off += 8;
    }
    c->x30 = o;
    c->x38 = t;
    fn_80083DC4(c, 3);
}
}
