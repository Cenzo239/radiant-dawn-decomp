/* Army split screen: the initialised data of the original file, the slide of the unit info window, its sprites and the
   start of the two screens opened from here. */
#include "game/rN_8025EEF0/divforce.h"

#pragma use_lmw_stmw on

extern "C" {

void* fn_80081194(void* script, void* parent);
f32 fn_8017F68C(f32 a, f32 b, f32 t, f32 d, int mode);
void fn_80083B78(void* p);
void fn_80083DC4(void* p, int label);
int fn_801D09F0(void);
void fn_800068A0(void* p, const char* q);
void fn_80006A2C(void* p);
void fn_800C4A58(void* p);
void fn_800C4AA8(void* p);
void fn_80253EE4(void* p, f32 v);
void* fn_80060728(void* p);
void fn_8011FE74(void* unit, int a);
u8* fn_8024BC94(void);

extern u8 lbl_803CAB38[];
extern u8 lbl_803CA870[];

struct FadeProc {
    u8 pad[0x30];
    s8 t;      /* 0x30 */
    u8 pad31[0x48 - 0x31];
    f32 a;     /* 0x48 */
    f32 b;     /* 0x4C */
};

struct SndProc { u8 pad[0x34]; u8 a[4]; u8 b[4]; };

struct SlotMenu {
    u8 pad[0x40];
    u8* m40;  /* 0x40 */
    u8* m44;  /* 0x44 */
    u8 pad48[0x4C - 0x48];
    s16 grp;  /* 0x4C */
    s16 idx;  /* 0x4E */
    s16 grp2; /* 0x50 */
    s16 idx2; /* 0x52 */
    s16 m54;  /* 0x54 */
    s16 m56;  /* 0x56 */
    int m58;  /* 0x58 */
};

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const char* lbl_80391A10[7][2];
extern void* lbl_80391AA8[12];
extern void* lbl_80391AD8[19];
extern char lbl_80391E28[];
#else
/* The initialised data of the original file: .data 0x80391A10..0x80391E48 (with the strings of the first tables in
   .rodata, 0x80372F10..0x80373070) and .sdata 0x804CAAD0..0x804CAB08. It has to stand in front of the unit's first
   function. */
void fn_8026700C(FadeProc* p), fn_802670D0(FadeProc* p), fn_80267194(SndProc* p), fn_802671FC(SndProc* p);
void fn_8026724C(void), fn_8026725C(u8* p), fn_80267268(SlotMenu* m), fn_80267360(SlotMenu* m), fn_80267470(SlotMenu* m);
void fn_80267568(SlotMenu* m), fn_80267678(u8* p), fn_802678AC(void* v);
void fn_802676A0(void* m), fn_802678C0(void* m), fn_802680FC(void* m), fn_802687FC(void* m), fn_802692FC(void* m);
void fn_8026961C(void* m), fn_8026972C(void* p);
u32 fn_8026806C(const void* m);
void fn_8026A114(void), fn_8026A118(void* p), fn_8026A144(void), fn_8026A154(void), fn_8026A164(void* p), fn_8026A1BC(void);
void fn_80068C08(void), fn_80068C58(void), fn_801930DC(void);

/* The sprites by language; [1] is for the wide screen. */
#pragma push
#pragma readonly_strings on
const char* lbl_80391A10[7][2] = {
    {"window/divforce.cms", "window/divforce_wide_en.cms"},
    {"window/divforce_en.cms", "window/divforce_wide_en.cms"},
    {"window/divforce_de.cms", "window/divforce_wide_de.cms"},
    {"window/divforce_fr.cms", "window/divforce_wide_fr.cms"},
    {"window/divforce_es.cms", "window/divforce_wide_es.cms"},
    {"window/divforce_it.cms", "window/divforce_wide_it.cms"},
    {"window/divforce_en.cms", "window/divforce_wide_en.cms"},
};
/* The window with a unit's data; fn_802692FC creates two. Label 1 slides it in, label 2 slides it out. */
void* lbl_80391A48[20] = {
    (void*)0x2003, (void*)"UnitInfoProc", (void*)0x100A,
    (void*)0x2004, (void*)fn_802671FC, (void*)0x200F, (void*)fn_80267194, (void*)0x2005, (void*)fn_8026972C,
    (void*)0x1001, (void*)0x100B,
    (void*)0x11001, (void*)0x201A, (void*)fn_802670D0, (void*)0x100C,
    (void*)0x21001, (void*)0x201A, (void*)fn_8026700C, (void*)0x100C, 0,
};
/* The items of the confirm menu */
const void* lbl_80391A98[3] = {&lbl_804CC024, &lbl_804CC02C, 0};
/* Opens the full unit info screen for the unit under the cursor (fn_80267568 creates it). */
void* lbl_80391AA8[12] = {
    (void*)0x2003, (void*)"DivForceXinfoProc", (void*)0x54911001, (void*)0x2004, (void*)fn_8026A144,
    (void*)0x100A, (void*)0x200F, (void*)fn_8026A114, (void*)0x100A, (void*)0x200F, (void*)fn_8026A118, 0,
};
/* Opens the unit list (fn_80267360 creates it). */
void* lbl_80391AD8[19] = {
    (void*)0x2003, (void*)"DivForceUlistProc", (void*)0x54911001, (void*)0x200F, (void*)fn_8026724C,
    (void*)0x32102, (void*)0x32, (void*)0x1104,
    (void*)0x200F, (void*)fn_8026A154, (void*)0x100A, (void*)0x200F, (void*)fn_8026A164, (void*)0x200F, (void*)fn_8026A1BC,
    (void*)0x100A, (void*)0x22103, (void*)0x32, 0,
};
/* Pointer to the member function Slot::clear, which fn_802676A0 applies to the slots it frees */
void* lbl_80391B24[3] = {0, (void*)-1, (void*)fn_802678AC};
/* The split screen itself (fn_8026A1CC creates it). Label 0: a unit is picked up, 1: it is put down, 2: both slots are
   swapped, 3: the confirm menu was answered, 4: the end, 5 and 6: the unit info or the unit list opens, and the cursor
   goes to the unit that was shown last. */
void* lbl_80391B30[55] = {
    (void*)0x2003, (void*)"DivForceProc", (void*)0x100A, (void*)0x2004, (void*)fn_8026961C,
    (void*)0x22103, (void*)0xC8, (void*)0x200F, (void*)fn_80068C58, (void*)0x200F, (void*)fn_801930DC,
    (void*)0x200F, (void*)fn_802692FC, (void*)0x2005, (void*)fn_802687FC, (void*)0x1104,
    (void*)0x1001, (void*)0x201A, (void*)fn_802680FC,
    (void*)0x11001, (void*)0x201A, (void*)fn_802678C0,
    (void*)0x21001, (void*)0x200F, (void*)fn_802676A0, (void*)0x100C,
    (void*)0x31001, (void*)0x200F, (void*)fn_80267678, (void*)0x100C,
    (void*)0x51001, (void*)0x200F, (void*)fn_80267568, (void*)0x200F, (void*)fn_80267470, (void*)0x1104,
    (void*)0x200F, (void*)fn_8026725C, (void*)0x5100C,
    (void*)0x61001, (void*)0x200F, (void*)fn_80267360, (void*)0x200F, (void*)fn_80267268, (void*)0x1104,
    (void*)0x200F, (void*)fn_8026725C, (void*)0x6100C,
    (void*)0x41001, (void*)0x32102, (void*)0xC8, (void*)0x1104, (void*)0x200F, (void*)fn_80068C08, 0,
};
#pragma pop
/* Virtual table of the split screen's process: the screen position of the slot under the cursor */
void* lbl_80391C0C[3] = {0, 0, (void*)fn_8026806C};

/* The virtual tables of the confirm menu: the item "no", the item "yes" and the menu. The entries with a comment are
   this file's own, the others belong to the base classes. */
void fn_80024DA0(void), fn_80024DA8(void), fn_80024DB0(void), fn_80024DB8(void), fn_80024DC0(void), fn_80024DC8(void);
void fn_80024DD0(void), fn_80024DD8(void), fn_80024DE0(void), fn_80024DF0(void), fn_80024DFC(void), fn_80024E18(void);
void fn_80024E20(void), fn_80069984(void), fn_80069B0C(void), fn_8006AF38(void), fn_800D5684(void);
void fn_8026A2A0(void), fn_8026A2E0(void), fn_8026A2E8(void), fn_8026A2F0(void), fn_8026A308(void), fn_8026A310(void);
void* lbl_80391C18[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_8026A2E8 /* name */, (void*)fn_80024DF0, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_800D5684, (void*)fn_8026A2E0 /* state 1: preselected */,
    (void*)fn_8006AF38,
    (void*)fn_8026A2A0 /* chosen */, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_80069B0C, (void*)fn_80069984,
};
void* lbl_80391C70[22] = {
    0, 0, (void*)fn_80024E18, (void*)fn_8026A310 /* name */, (void*)fn_80024DF0, (void*)fn_80024E20, (void*)fn_80024DFC,
    (void*)fn_80024DE0, (void*)fn_80024DD8, (void*)fn_800D5684, (void*)fn_8026A308 /* state 0 */,
    (void*)fn_8006AF38,
    (void*)fn_8026A2F0 /* chosen */, (void*)fn_80024DD0, (void*)fn_80024DC8, (void*)fn_80024DC0, (void*)fn_80024DB8,
    (void*)fn_80024DB0, (void*)fn_80024DA8, (void*)fn_80024DA0, (void*)fn_80069B0C, (void*)fn_80069984,
};
void fn_80024E40(void), fn_80024E4C(void), fn_80024E58(void), fn_80024E80(void), fn_80024E90(void), fn_80024E98(void);
void fn_80024EA0(void), fn_80024EB4(void), fn_80024EBC(void), fn_80024EC4(void), fn_80051EC8(void), fn_80051ED0(void);
void fn_80051EDC(void), fn_80051EE8(void), fn_80051EF4(void), fn_80051EFC(void), fn_80051F04(void), fn_80051F0C(void);
void fn_80051F14(void), fn_80051F4C(void), fn_80051FC4(void), fn_80068EC4(void), fn_8006A7EC(void), fn_8006A834(void);
void fn_8006A950(void), fn_8006AA70(void), fn_8006ABFC(void), fn_8006AD0C(void), fn_8006AD14(void), fn_800D45A8(void);
void fn_800D4CF0(void), fn_800D4D68(void), fn_800D4DFC(void), fn_8026A318(void), fn_8026A320(void);
void* lbl_80391CC8[37] = {
    0, 0, (void*)fn_8026A318 /* title */, (void*)fn_80024EA0, (void*)fn_8006A950,
    (void*)fn_8026A320 /* on opening: clears the answer */, (void*)fn_8006A7EC, (void*)fn_8006A834,
    (void*)fn_8006AD14, (void*)fn_8006AD0C, (void*)fn_80024E98, (void*)fn_80024E90,
    (void*)fn_8006AA70, (void*)fn_8006ABFC, (void*)fn_800D4CF0, (void*)fn_800D4D68, (void*)fn_800D4DFC, (void*)fn_80024E80,
    (void*)fn_80051F0C, (void*)fn_80051FC4, (void*)fn_80051F04, (void*)fn_80051EFC, (void*)fn_80024EC4, (void*)fn_80051EC8,
    (void*)fn_80051F4C, (void*)fn_80051F14, (void*)fn_80024EBC, (void*)fn_80024EB4, (void*)fn_80051EF4, (void*)fn_80051EE8,
    (void*)fn_80051EDC, (void*)fn_80051ED0, (void*)fn_80024E58, (void*)fn_80024E4C, (void*)fn_80024E40, (void*)fn_800D45A8,
    (void*)fn_80068EC4,
};

/* The strings of the functions. The original has one writable object for every literal, equal ones included, as this
   compiler makes them for functions defined inside a class; so they are not in the order of the functions. */
char lbl_80391D5C[] = "SFX_SYS_CURSOR_WINDOW_MOVE1";    /* fn_802678C0, fn_802680FC */
char lbl_80391D78[] = "MESS_LIST_DIV1";                 /* fn_802692FC */
char lbl_80391D88[] = "MESS_LIST_DIV3";                 /* fn_802680FC */
char lbl_80391D98[] = "SFX_SYS_SELECT1";
char lbl_80391DA8[] = "MH_DIVF_FORCED";
char lbl_80391DB8[] = "MESS_LIST_DIV1";
char lbl_80391DC8[] = "SFX_SYS_CANCEL1";                /* fn_802678C0 */
char lbl_80391DD8[] = "SFX_SYS_UNIT_CHANGE1";
char lbl_80391DF0[] = "MH_DIVF_SAMEUNIT";
char lbl_80391E04[] = "MH_DIVF_FORCED";
char lbl_80391E14[] = "MESS_LIST_DIV2";
char lbl_80391E28[] = "SFX_SYS_SELECT1";                /* fn_8026724C */
char lbl_80391E38[] = "SFX_SYS_SELECT1";                /* fn_8026A2A0 */
char lbl_804CAAD0[] = "M_ASK_N";                        /* fn_8026A2E8 */
char lbl_804CAAD8[] = "M_ASK_Y";                        /* fn_8026A310 */
char lbl_804CAAE0[] = "MD_DF";                          /* fn_8026A318 */
char lbl_804CAAE8[] = "/%3d";                           /* fn_8026972C */
char lbl_804CAAF0[] = "%3d";
char lbl_804CAAF4[] = "MP_HP";
char lbl_804CAAFC[] = "%2d";
char lbl_804CAB00[] = "MP_LV";
#endif

void fn_8026700C(FadeProc* p) {
    p->a = fn_8017F68C(0.0f, 64.0f, p->t, 4.0f, 5);
    p->b = fn_8017F68C(1.0f, 0.0f, p->t, 4.0f, 5);
    if (++p->t > 4) {
        fn_80083B78(p);
    }
}

void fn_802670D0(FadeProc* p) {
    p->a = fn_8017F68C(64.0f, 0.0f, p->t, 4.0f, 5);
    p->b = fn_8017F68C(0.0f, 1.0f, p->t, 4.0f, 5);
    if (++p->t > 4) {
        fn_80083B78(p);
    }
}

void fn_80267194(SndProc* p) {
    int lang = (s8)fn_8024BC94()[0x1BC8];
    fn_800068A0(p->a, lbl_80391A10[lang][fn_801D09F0()]);
    fn_800C4A58(p->b);
}

void fn_802671FC(SndProc* p) {
    if (*(int*)p->a != 0) {
        fn_80006A2C(p->a);
    }
    if (*(int*)p->b != 0) {
        fn_800C4AA8(p->b);
    }
}

void fn_8026724C(void) { fn_80253EE4(lbl_80391E28, 0.0f); }

void fn_8026725C(u8* p) { fn_80083DC4(p, (u8)*(int*)(p + 0x58)); }

void fn_80267268(SlotMenu* m) {
    void* want = *(void**)((u8*)fn_80060728(lbl_803CAB38) + 0x28);
    int i;
    int g;
    Slot* row = lbl_80430740[0];
    for (g = 0; g < 3; g++, row += 20) {
        Slot* e = row;
        for (i = 0; i < 20; e++, i++) {
            if (want == e->unit) {
                m->grp = g;
                m->idx = i;
                goto done;
            }
        }
    }
done:
    m->m54 = -0x8000;
    m->m56 = -0x8000;
    switch (m->m58) {
    case 1:
        *(void**)(m->m44 + 0x3C) = lbl_80430740[m->grp][m->idx].unit;
        break;
    default:
        *(void**)(m->m40 + 0x3C) = lbl_80430740[m->grp][m->idx].unit;
        break;
    }
}

void fn_80267360(SlotMenu* m) {
    int i2;
    void* u;
    int i;
    Slot* e2;
    Slot* e;
    Slot* e3;
    int i3;

    for (i = 0, e = lbl_80430740[0]; i < 20 && e->unit != 0; e++, i++) {
        fn_8011FE74(e->unit, 8);
    }
    for (i2 = 0, e2 = lbl_80430740[1]; i2 < 20 && e2->unit != 0; e2++, i2++) {
        fn_8011FE74(e2->unit, 9);
    }
    for (i3 = 0, e3 = lbl_80430740[2]; i3 < 20 && e3->unit != 0; e3++, i3++) {
        fn_8011FE74(e3->unit, 10);
    }
    u = lbl_80430740[m->grp][m->idx].unit;
    *(void**)((u8*)fn_80081194(lbl_80391AD8, m) + 0x30) = u;
}

void fn_80267470(SlotMenu* m) {
    void* want = *(void**)((u8*)fn_80060728(lbl_803CAB38) + 0x24);
    int i;
    int g;
    Slot* row = lbl_80430740[0];
    for (g = 0; g < 3; g++, row += 20) {
        Slot* e = row;
        for (i = 0; i < 20; e++, i++) {
            if (want == e->unit) {
                m->grp = g;
                m->idx = i;
                goto done;
            }
        }
    }
done:
    m->m54 = -0x8000;
    m->m56 = -0x8000;
    switch (m->m58) {
    case 1:
        *(void**)(m->m44 + 0x3C) = lbl_80430740[m->grp][m->idx].unit;
        break;
    default:
        *(void**)(m->m40 + 0x3C) = lbl_80430740[m->grp][m->idx].unit;
        break;
    }
}

void fn_80267568(SlotMenu* m) {
    int i2;
    void* u;
    int i;
    Slot* e2;
    Slot* e;
    Slot* e3;
    int i3;

    for (i = 0, e = lbl_80430740[0]; i < 20 && e->unit != 0; e++, i++) {
        fn_8011FE74(e->unit, 8);
    }
    for (i2 = 0, e2 = lbl_80430740[1]; i2 < 20 && e2->unit != 0; e2++, i2++) {
        fn_8011FE74(e2->unit, 9);
    }
    for (i3 = 0, e3 = lbl_80430740[2]; i3 < 20 && e3->unit != 0; e3++, i3++) {
        fn_8011FE74(e3->unit, 10);
    }
    u = lbl_80430740[m->grp][m->idx].unit;
    *(void**)((u8*)fn_80081194(lbl_80391AA8, m) + 0x30) = u;
}

void fn_80267678(u8* p) {
    if (*(int*)(lbl_803CA870 + 0x18) != 0) {
        fn_80083DC4(p, 4);
    } else {
        p[0x4A] = 1;
    }
}

void fn_802678AC(void* v) {
    Slot* s = (Slot*)v;
    s->unit = 0;
    s->b = 0;
    s->a = 0;
}

}
