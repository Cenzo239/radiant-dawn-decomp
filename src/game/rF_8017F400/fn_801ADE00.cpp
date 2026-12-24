/* The trial maps: set-up, keys and end of the menu that chooses one and of the screen with its result, and the scripts of
 * the two processes. fn_801AEB78.cpp has the menu's two states, fn_801ADED4.cpp draws it; fn_801AF104.cpp and
 * fn_801AF2A8.cpp draw the result. */
#include "game/rF_8017F400/u_801ADE00.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D68C) */

extern "C" {

class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38();
    virtual u32 rep();  /* +0x3C */
    virtual void v40(); virtual void v44();
    virtual u32 held(); /* +0x48 */
};

extern Pad* lbl_804CB5B8;
extern u8 lbl_803CAB38[]; /* the save */
extern void memset(void* p, int v, u32 n);
extern void* memcpy(void* d, const void* s, u32 n);
extern const char* fn_800D0864(const char* id); /* text of a message */
extern void fn_800068A0(void* res, const char* path);
extern void fn_80006A2C(void* p);
extern void fn_80078E24(void* p);
extern void* fn_80078CCC(u32 size, const char* tag, int arg);
extern void fn_80253EE4(const char* s, f32 v); /* sound effect */
extern void fn_802512C4(f32 v);
extern void fn_800CD4A4(int a); /* label at which the script of the scenes goes on */
extern void fn_800CD548(int a); /* sets the chapter */
extern void fn_8007E154(void);
extern void fn_8007E164(void);
extern void fn_8007E4E4(f32 x, f32 y, f32 z, f32 w);
extern void fn_801D5DFC(void);
extern void fn_801D607C(void);
/* starts a child of a process, which calls cb with that process every frame */
#if TARGET_PC
extern FE10_PROTO void* fn_80177284(ptr32<const void>, void* parent);
#else
extern void* fn_80177284(void* cb, void* parent);
#endif
extern void* fn_80081194(void* cls, void* parent);
extern void fn_80081A90(void* p);
extern void fn_80083B78(void* p); /* ends the current command of the script */
extern void fn_80083DC4(void* p, int r); /* jumps to a label of the script */

/* cuts the explanation of the chosen map into lines */
#pragma push
#pragma use_lmw_stmw on
void fn_801ADE00(TrialMenu* m) {
    int z = 0;
    int i;
    int n;
    const char* q;
    const char* start;
    m->line[0][0] = z;
    m->line[1][0] = z;
    m->line[2][0] = z;
    m->line[3][0] = z;
    m->line[4][0] = z;
    q = fn_800D0864(m->text[m->cursor[0].sel]);
    start = q;
    n = 0;
    i = 0;
    while (1) {
        if (*q == 0 || *q == '\n') {
            if (n > 0) {
                memcpy(m->line[i], start, n);
            }
            m->line[i][n] = z;
            i++;
            if (*q == 0) {
                break;
            }
            q++;
            n = 0;
            start = q;
        } else {
            q++;
            n++;
        }
    }
    m->lineCount = i;
}

void fn_801AEA74(TrialMenuProc* p) {
    TrialMenu* m = p->menu;
    memset(m, 0, sizeof(TrialMenu));
    m->picAlpha = 0xFF;
    m->name[0] = "MTM_TRI_MAP1";
    m->text[0] = "MTM_TRI_MAP1_EX";
    m->map[0] = 0;
    m->name[1] = "MTM_TRI_MAP2";
    m->text[1] = "MTM_TRI_MAP2_EX";
    m->map[1] = 1;
    m->name[2] = "MTM_TRI_MAP3";
    m->text[2] = "MTM_TRI_MAP3_EX";
    m->map[2] = 2;
    m->name[3] = "MTM_TRI_MAP4";
    m->text[3] = "MTM_TRI_MAP4_EX";
    m->map[3] = 3;
    m->name[4] = "MTM_TRI_MAP5";
    m->text[4] = "MTM_TRI_MAP5_EX";
    m->map[4] = 4;
    m->name[5] = "MTM_TRI_MAP6";
    m->text[5] = "MTM_TRI_MAP6_EX";
    m->map[5] = 5;
    m->count = 6;
    m->oldPic = -1;
    m->pic = m->map[m->cursor[0].sel];
    fn_800068A0(&m->arch, "window/trialmenu.tpl");
}

#pragma pop

static inline void MoveCursor(TrialMenu* m, s16 y) {
    m->cursor[0].moveTime = 4;
    m->cursor[0].fromX = m->cursor[0].x;
    m->cursor[0].fromY = m->cursor[0].y;
    m->cursor[0].toX = 0x31;
    m->cursor[0].toY = y;
}

/* keys of the list */
void fn_801AEC38(TrialMenuProc* p) {
    TrialMenu* m = p->menu;
    u32 held = lbl_804CB5B8->held();
    u32 rep = lbl_804CB5B8->rep();
    s16 sel = m->cursor[0].sel;
    if (held & 0x400) {
        fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
        fn_80083DC4(p, 1);
        return;
    }
    if (held & 0x800) {
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        fn_800CD4A4(8);
        fn_80083DC4(p, 2);
        return;
    }
    if (rep & 0x800008) {
        m->cursor[0].sel = sel - 1;
        if (m->cursor[0].sel < 0) {
            m->cursor[0].sel = 0;
        }
    }
    if (rep & 0x400004) {
        m->cursor[0].sel++;
        if (m->cursor[0].sel > m->count - 1) {
            m->cursor[0].sel = m->count - 1;
        }
    }
    if (sel != m->cursor[0].sel) {
        MoveCursor(m, m->cursor[0].sel * 0x18 + 0x78);
        fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE1", 0.0f);
        m->oldPic = m->pic;
        m->pic = m->map[m->cursor[0].sel];
        m->picAlpha = 0;
    }
}

/* keys of the window that asks about the chosen map */
void fn_801AEE9C(TrialMenuProc* p) {
    TrialMenu* m = p->menu;
    u32 held = lbl_804CB5B8->held();
    u32 rep = lbl_804CB5B8->rep();
    s16 sel = m->cursor[1].sel;
    if (held & 0x400) {
        if (sel == 0) {
            fn_80253EE4("SFX_SYS_SELECT3", 0.0f);
            fn_800CD548(m->map[m->cursor[0].sel] + 0x5B);
            fn_800CD4A4(0x23);
            fn_80083DC4(p, 2);
        } else {
            fn_80253EE4("SFX_SYS_SELECT1", 0.0f);
            fn_80083DC4(p, 0);
        }
        return;
    }
    if (held & 0x800) {
        fn_80253EE4("SFX_SYS_CANCEL1", 0.0f);
        fn_80083DC4(p, 0);
        return;
    }
    if (rep & 0x100001) {
        m->cursor[1].sel = 0;
        m->cursor[1].moveTime = 4;
        m->cursor[1].fromX = m->cursor[1].x;
        m->cursor[1].fromY = m->cursor[1].y;
        m->cursor[1].toX = 0x1BD;
        m->cursor[1].toY = 0x3D;
    }
    if (rep & 0x200002) {
        m->cursor[1].sel = 1;
        m->cursor[1].moveTime = 4;
        m->cursor[1].fromX = m->cursor[1].x;
        m->cursor[1].fromY = m->cursor[1].y;
        m->cursor[1].toX = 0x1FE;
        m->cursor[1].toY = 0x3D;
    }
    if (sel != m->cursor[1].sel) {
        fn_80253EE4("SFX_SYS_CURSOR_WINDOW_MOVE2", 0.0f);
    }
}

void fn_801AF040(TrialMenuProc* p) {
    TrialMenu* m = p->menu;
    fn_80006A2C(&m->arch);
    fn_80078E24(m);
}

void fn_801AF078(TrialResultProc* p) {
    TrialResult* r = p->result;
    fn_802512C4(1000.0f);
    r->state = 0;
    r->unk4 = 0;
    r->time = *(s64*)(lbl_803CAB38 + 0xA8);
    fn_800068A0(&r->arch, "window/achieve.cms");
    fn_801D5DFC();
    p->draw = fn_80177284((void*)fn_801AFEB0, p);
}

void fn_801AFEB0(TrialResultProc* p) {
    TrialResult* r = p->result;
    fn_8007E154();
    fn_8007E4E4(0.0f, 0.0f, 30.0f, 1.0f);
    fn_8007E164();
    fn_801AF104(r);
    fn_801AF2A8(r, 64.0f, 128.0f);
}

/* waits for a key */
void fn_801AFF0C(TrialResultProc* p) {
    TrialResult* r = p->result;
    u32 held = lbl_804CB5B8->held();
    switch (r->state) {
    case 0:
        r->state = 1;
        r->unk4 = 0;
        break;
    case 1:
        if ((held & 0x400) || (held & 0x800)) {
            fn_80083B78(p);
        }
        break;
    }
}

void fn_801AFF9C(TrialResultProc* p) {
    TrialResult* r = p->result;
    fn_801D607C();
    if (p->draw != NULL) {
        fn_80081A90(p->draw);
    }
    if (r->arch != NULL) {
        fn_80006A2C(&r->arch);
    }
    fn_80078E24(r);
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80389258[];
extern void* lbl_803892D4[];
#else
extern void fn_80185C84(void* parent); /* starts the moving background of the menus */

#pragma push
#pragma pool_strings off /* the names of the processes are objects of their own, in front of the pool */

/* The processes (format: rJ_800799AC/NOTES.md). The lower half of a command word is its opcode, the upper half its
 * argument:
 *   0x2003 name of the process          0x2005 call every frame, after the script
 *   0x200F call                         0x201A call every frame, until fn_80083B78 or a jump (fn_80083DC4)
 *   0x1001 label                        0x100A wait one frame
 *   0x2102 screen fade (kind: 1 dark at once, 2 in, 3 out; milliseconds)
 *   0x1104 wait for the end of the fade 0      end */
void* lbl_80389258[] = {
    (void*)0x2003, (void*)"E_TrialMenu",
    (void*)0x100A,
    (void*)0x00032102, (void*)100,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801AEA74, /* sets the menu up */
    (void*)0x2005, (void*)fn_801ADED4, /* draws it */
    (void*)0x200F, (void*)fn_80185C84,
    (void*)0x00022102, (void*)250,
    (void*)0x1001,                     /* 0: the list of the maps */
    (void*)0x200F, (void*)fn_801AEB78,
    (void*)0x201A, (void*)fn_801AEC38, /* its keys: on to 1, or out by 2 */
    (void*)0x00011001,                 /* 1: the window that asks about the chosen one */
    (void*)0x200F, (void*)fn_801AEDC4,
    (void*)0x201A, (void*)fn_801AEE9C, /* its keys: back to 0, or on to the map by 2 */
    (void*)0x00021001,                 /* 2: the end */
    (void*)0x00032102, (void*)250,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_801AF040, /* frees it */
    0,
};
void* lbl_803892D4[] = {
    (void*)0x2003, (void*)"E_TrialResult",
    (void*)0x00012102, (void*)0,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801AF078, /* sets the screen up; its drawing is a process of its own */
    (void*)0x200F, (void*)fn_80185C84,
    (void*)0x00022102, (void*)300,
    (void*)0x1104,
    (void*)0x201A, (void*)fn_801AFF0C, /* until a key */
    (void*)0x00032102, (void*)300,
    (void*)0x1104,
    (void*)0x00631001,                 /* 99: a label that nothing jumps to */
    (void*)0x200F, (void*)fn_801AFF9C, /* frees it */
    0,
};
#pragma pop
#endif

/* starts the menu */
void fn_801B0000(void* parent) {
    TrialMenuProc* p = (TrialMenuProc*)fn_80081194(lbl_80389258, parent);
    p->menu = (TrialMenu*)fn_80078CCC(sizeof(TrialMenu), "", 0);
}

/* starts the screen with the result */
void fn_801B0054(void* parent) {
    TrialResultProc* p = (TrialResultProc*)fn_80081194(lbl_803892D4, parent);
    p->result = (TrialResult*)fn_80078CCC(sizeof(TrialResult), "", 0);
}

}
