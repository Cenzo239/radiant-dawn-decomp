/* fn_80226410 (0x3C8): page of the "assign skill" screen (its script is below, label 6): moves the unit list, the unit's
 * skills and the name box to their places and opens the menu "learn a skill / remove a skill" for the unit.
 *
 * This file also has the data of the unit 0x8022516C-0x802291A8: .data 0x8038FF18-0x80390238 and .sbss
 * 0x804CBF08-0x804CBF20. Exact; names and fields are guesses. */
#include "game/rI_801DD7D4/fn_wf.h"
#include "game/rI_801DD7D4/assign_skill.h"
#pragma auto_inline off
extern "C" {
void* fn_801E5640(void*, int, int);
void fn_801E5734(void*, void*);
void fn_801E518C(void*, void*, int, f32);
void fn_801E41E4(void*, void*, void*, int);
f32 fn_801E3468(void*);
void* fn_800D5448(void*, void*, int);
extern u8 lbl_8038C8A8[];
struct XY { s16 x, y; };
struct Wy { void* vt; int rc; s16 id; s16 x, y, x1, y1; u8 pe[0x1e]; f32 a30, a34; u8 p38[4]; Wy* parent; const char* a40; u8 p44[8]; u8 a4c, a4d, a4e, p4f; u8 a50; u8 p51[0x13]; const char* a64; };
struct S5 { u8 p[0x44]; Wy* a44; Wy* a48; Wy* a4c; };
struct Pe { void* vt; void* vt2; s16 x8, xa, xc, xe, x10, x12, x14, x16; f32 x18; s16 x1c, x1e; };
static inline void mv(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E459C(s, w, &p, f); }
static inline void mv4(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E41E4(s, w, &p, f); }
static inline void setHelpR(void* s, const char* const& str) { Wy* h = (Wy*)fn_801E5640(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
static inline void setPos(Wy* w, s16 x, s16 y) { s16 ww = w->x1 - w->x; w->x = x; w->x1 = x + ww; s16 hh = w->y1 - w->y; w->y1 = y + hh; w->y = y; }
/* The two entries of the menu: objects with a vtable only, except for the reason why the first one is greyed (see
 * fn_8022906C: -1 six skills already, -2 no capacity left, -3 nothing to learn). */
struct LearnEntry { void* vt; s8 why; };
struct RemoveEntry { void* vt; };
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern s8 lbl_804CBF08, lbl_804CBF18;
extern LearnEntry lbl_804CBF10;
extern RemoveEntry lbl_804CBF1C;
extern u8 lbl_8038FF18[], lbl_80390140[], lbl_803900E8[];
#else
void fn_80226410(S5*);
void fn_8002460C(void), fn_80024DA0(void), fn_80024DA8(void), fn_80024DB0(void), fn_80024DB8(void), fn_80024DC0(void);
void fn_80024DC8(void), fn_80024DD0(void), fn_80024DD8(void), fn_80024DE0(void), fn_80024DFC(void), fn_80024E18(void);
void fn_80024E20(void), fn_80058718(void), fn_800D568C(void), fn_80119F24(void), fn_801DE348(void), fn_801DE3B8(void);
void fn_801DE450(void), fn_801E58A0(void);
void fn_8022516C(void), fn_80225470(void), fn_80225650(void), fn_80225DB4(void), fn_8022609C(void), fn_802267D8(void);
void fn_80226C14(void), fn_80226DF8(void), fn_80227358(void), fn_80227528(void), fn_8022776C(void), fn_80227950(void);
void fn_80227B2C(void), fn_80227DFC(void), fn_80228118(void), fn_8022860C(void), fn_802286A4(void), fn_80228900(void);
void fn_802289EC(void), fn_80228BB8(void), fn_80228C78(void), fn_80228DC4(void), fn_80228E5C(void), fn_80228F74(void);
void fn_80228F80(void), fn_80228F8C(void), fn_8022906C(void), fn_80229190(void), fn_8022919C(void);

/* The entries, built on the first call, each behind its guard byte, and the list the menu gets. */
s8 lbl_804CBF08;
LearnEntry lbl_804CBF10;
s8 lbl_804CBF18;
RemoveEntry lbl_804CBF1C;
void* lbl_8038FF18[3] = { &lbl_804CBF10, &lbl_804CBF1C, NULL };

/* Process script of the screen, started by fn_80228D38. A command word holds the opcode in bits 0-11, the length in words
 * in bits 12-15 and an argument in the upper half (format: rJ_800799AC/NOTES.md). Used here:
 *   0x2003 name                      0x100A sleep
 *   0x2004 callback at the end       0x100C go to a label
 *   0x2005 callback of every frame   0x200F call
 *   0x1001 label                     0x201A call every frame until fn_80083B78 stops it
 *   0x2010 go to a label if the call returns nonzero, 0x2011 if it returns zero
 *   0x2102, 0x2103 screen fade (operand: its time), 0x1104 wait for it, 0x1023 the parent goes on
 *   0x1200 go to a label (low byte) if this is the answer of the menu (high byte), 0x1201 if it was cancelled */
#pragma push
#pragma pool_strings off
void* lbl_8038FF24[109] = {
    (void*)0x2003, (void*)"BaseAssignSkillProc",
    (void*)0x54911001,
    (void*)0x2004, (void*)fn_80225470,
    (void*)0x100A,
    (void*)0x2005, (void*)fn_801E58A0,
    (void*)0x22010, (void*)fn_80058718,
    (void*)0x22010, (void*)fn_8002460C,
    (void*)0x11001,
    (void*)0x22103, (void*)300,
    (void*)0x100C,
    (void*)0x21001,
    (void*)0x72102, (void*)300,
    (void*)0x100C,
    (void*)0x1001,
    (void*)0x200F, (void*)fn_8022516C, /* caption and help bar */
    (void*)0x31001,
    (void*)0x200F, (void*)fn_80225650, /* builds the lists */
    (void*)0x41001, /* choose a unit */
    (void*)0x200F, (void*)fn_80225DB4,
    (void*)0x51001,
    (void*)0x201A, (void*)fn_8022609C,
    (void*)0x61001, /* learn or remove? */
    (void*)0x200F, (void*)fn_80226410,
    (void*)0x1104,
    (void*)0x41201,
    (void*)0x80071200,
    (void*)0x810C1200,
    (void*)0x54911001,
    (void*)0x71001, /* choose the skill to learn */
    (void*)0x200F, (void*)fn_802267D8,
    (void*)0x81001,
    (void*)0x200F, (void*)fn_80226C14,
    (void*)0x91001,
    (void*)0x201A, (void*)fn_80226DF8,
    (void*)0xA1001, /* question */
    (void*)0x200F, (void*)fn_80227358,
    (void*)0x201A, (void*)fn_80227528,
    (void*)0xB1001, /* learns it */
    (void*)0x200F, (void*)fn_8022776C,
    (void*)0x201A, (void*)fn_80227950,
    (void*)0x8100C,
    (void*)0xC1001, /* choose the skill to remove */
    (void*)0x200F, (void*)fn_80227B2C,
    (void*)0xD1001,
    (void*)0x200F, (void*)fn_80227DFC,
    (void*)0xE1001,
    (void*)0x201A, (void*)fn_80228118,
    (void*)0xF1001, /* question */
    (void*)0x200F, (void*)fn_8022860C,
    (void*)0x201A, (void*)fn_802286A4,
    (void*)0x101001, /* removes it */
    (void*)0x200F, (void*)fn_80228900,
    (void*)0x201A, (void*)fn_802289EC,
    (void*)0xD100C,
    (void*)0x111001, /* back from the unit's info page (fn_801E6C44): selects the unit it showed last */
    (void*)0x200F, (void*)fn_80228BB8,
    (void*)0x1104,
    (void*)0x11100C,
    (void*)0x121001, /* back from the list of units (fn_801E6D50) */
    (void*)0x200F, (void*)fn_80228C78,
    (void*)0x12100C,
    (void*)0x131001, /* leave */
    (void*)0x1104,
    (void*)0x142010, (void*)fn_80058718,
    (void*)0x142010, (void*)fn_8002460C,
    (void*)0x32103, (void*)300,
    (void*)0x1104,
    (void*)0x141001,
    (void*)0x152011, (void*)fn_80058718,
    (void*)0x152011, (void*)fn_8002460C,
    (void*)0x72103, (void*)300,
    (void*)0x1023,
    (void*)0x100A,
    (void*)0x151001,
    0,
};
#pragma pop

/* pointer to the member function fn_80119F24 ("can this unit learn the skill?"), for fn_802267D8 */
void* lbl_803900D8[3] = { 0, (void*)-1, (void*)fn_80119F24 };

/* Vtables of the two entries (class MenuItem of rK_800CF8BC/menu.h) and the strings of their functions. In the original
 * these functions are inline members: their tables and strings are weak objects, so the code reaches them by name and
 * never through the start of .data. */
__declspec(weak) void* lbl_803900E8[22] = { /* remove */
    0, 0,
    (void*)fn_80024E18,
    (void*)fn_80228F80, /* 0x0C text */
    (void*)fn_80228F74, /* 0x10 help text */
    (void*)fn_80024E20, (void*)fn_80024DFC, (void*)fn_80024DE0, (void*)fn_80024DD8,
    (void*)fn_80228E5C, /* 0x24 state: 0 usable, 2 greyed */
    (void*)fn_800D568C,
    (void*)fn_801DE450, /* 0x2C draw */
    (void*)fn_80228DC4, /* 0x30 chosen */
    (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8, (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0,
    (void*)fn_801DE348, (void*)fn_801DE3B8,
};
__declspec(weak) void* lbl_80390140[22] = { /* learn */
    0, 0,
    (void*)fn_80024E18,
    (void*)fn_8022919C, /* 0x0C text */
    (void*)fn_80229190, /* 0x10 help text */
    (void*)fn_80024E20, (void*)fn_80024DFC, (void*)fn_80024DE0, (void*)fn_80024DD8,
    (void*)fn_8022906C, /* 0x24 state: 0 usable, 2 greyed */
    (void*)fn_800D568C,
    (void*)fn_801DE450, /* 0x2C draw */
    (void*)fn_80228F8C, /* 0x30 chosen */
    (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8, (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0,
    (void*)fn_801DE348, (void*)fn_801DE3B8,
};
__declspec(weak) char lbl_80390198[] = "MMM_GET_SKL";            /* fn_8022919C */
__declspec(weak) char lbl_803901A4[] = "MH_BGETONSKILL";         /* fn_80229190 */
__declspec(weak) char lbl_803901B4[] = "MH_EDU_SKL_NODSKILL_NG"; /* fn_80228F8C, nothing to learn */
__declspec(weak) char lbl_803901CC[] = "MH_EDU_SKL_CAPACITY_NG"; /* no capacity left */
__declspec(weak) char lbl_803901E4[] = "MH_EDU_SKL_SKILLNUM_NG"; /* six skills already */
__declspec(weak) char lbl_803901FC[] = "MMM_DROP_SKL";           /* fn_80228F80 */
__declspec(weak) char lbl_80390210[] = "MH_BGETOFFSKILL";        /* fn_80228F74 */
/* fn_80228DC4 (not weak only for tools/build/place.py, which looks for the weak objects between two others) */
char lbl_80390220[] = "MH_EDU_SKL_GETOFF_NG";
#endif
#define LZ(g, o, v) if (!g) { g = 1; o.vt = v; }
#define CHAIN(o, fld, fn, v0, v1, v2, v3) { \
    Wy* p; Wy* q; Wy* r; Wy* t; \
    v0 = (o)->fld; p = (o)->parent; \
    if (p) { v1 = p->fld; q = p->parent; if (q) { v2 = q->fld; r = q->parent; if (r) { v3 = r->fld; t = r->parent; if (t) { v3 *= fn(t); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
}
#define FIND(v, id_, fld) v = (Wy*)fn_801E5640(s, id_, 0); if (v == NULL) { v = s->fld; fn_801E5448(s, v); }
static inline Pe* mk() {
    Pe* e = (Pe*)fn_80079150(0x20);
    if (e) {
        e->vt = lbl_8038FF18;
        e->vt2 = lbl_8038C8A8;
        e->x8 = 0;
        e->xa = 0;
        e->xc = 0x80;
        e->xe = 0;
        e->x10 = 2;
        e->x12 = 0xc;
        e->x14 = 0x10;
        e->x16 = 0;
        e->x18 = 0.0f;
        e->x1c = 0x20;
        e->x1e = 4;
    }
    return e;
}
void fn_80226410(S5* s) {
    Wy* a;
    Wy* b;
    Wy* d;
    f32 v3, v2, v1, v0;
    FIND(a, 0x81, a44)
    if (a->y != 0x1c) mv(s, a, a->x, 0x1c, 1);
    CHAIN(a, a34, fn_801E3468, v0, v1, v2, v3)
    if (0.5f != v0) fn_801E518C(s, a, 1, 0.5f);
    a->a50 = 0;
    FIND(b, 0x82, a4c)
    if (b->x != 0x20) mv(s, b, 0x20, b->y, 0);
    b->a4c = 0;
    d = (Wy*)fn_801E5640(s, 0x83, 0);
    if (d == NULL) {
        b = s->a48;
        fn_801E5448(s, b);
        setPos(b, b->x, 0xe0);
        if (b->x != 0x150 || b->y != 0xe0) mv(s, b, 0x150, 0xe0, 0);
    } else {
        if (d->x != 0x150 || d->y != 0xe0) mv4(s, d, 0x150, 0xe0, 0);
    }
    {
        Wy* t = (Wy*)fn_801E5640(s, 0x80, 0);
        t->a40 = "MESS_EDU_SKL_SELECTOP";
        fn_801E5734(s, a);
    }
    LZ(lbl_804CBF08, lbl_804CBF10, lbl_80390140);
    LZ(lbl_804CBF18, lbl_804CBF1C, lbl_803900E8);
    {
        Pe* e = mk();
        e->xc = 0x78;
        e->x8 = 0x181;
        e->xa = 0x109;
        e->x14 = 0;
        e->x18 = 200.0f;
        e->x1e = 4;
        fn_800D5448(e, s, 0);
    }
    setHelpR(s, "MESS_EDU_SKL_HELP01");
}
}
