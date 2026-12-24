/* Class change: the steps of the process "E_CCProc", the scripts of it and of its scene, and the functions that start
 * it. */
#include "game/rF_8017F400/u_80185C8C.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036BCAC) */

extern "C" {

class Pad {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual u32 getTrigger(); /* vtable +0x34 */
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual u32 getHeld();    /* vtable +0x48 */
};

typedef struct Model Model;
typedef struct ModelNode {
    u8 pad[0x8];
    s16 unk8;                   /* 0x08 */
    u8 padA[0x98 - 0xA];
    void (*onStart)(void);      /* 0x98 */
    void (*onUpdate)(Model* m); /* 0x9C */
    void (*onEnd)(void);        /* 0xA0 */
} ModelNode;

struct Model {
    u8 pad[0x30];
    ModelNode* node; /* 0x30 */
};

extern Pad* lbl_804CB5B8;
extern u32 lbl_804CB700;
extern u8 lbl_803C8DA0[0xD0];
extern void* fn_80081194(void* cls, void* parent); /* create process with parent */
extern void* fn_80083B84(void* cls);               /* find process */
extern u8 fn_8013B9CC(void);
extern void fn_80134E30(void);
extern void fn_80253EE4(f32 vol, const char* name); /* play SFX */
extern void fn_80250D64(f32 a, f32 b, int ch);
extern void fn_800E4B20(Model* m, int frame);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
extern void fn_80185C8C(void);
extern void fn_80185CA0(void);
extern void fn_80185D08(void);
extern void fn_80185D0C(CCScene* p);
extern void fn_80186544(CCScene* p);
extern void fn_80186668(CCScene* p);
extern void fn_801866B0(CCScene* p);
extern void fn_80186768(CCScene* p);

#pragma pool_strings off /* the name is an object of its own, not part of the functions' pool */
/* Script of the scene. The lower half of a command word is its opcode, the upper half its argument:
 *   0x2003 name of the process          0x2004 callback at its end
 *   0x200F call                         0x201A call every frame, until fn_80083B78 or a jump (fn_80083DC4)
 *   0x1001 label                        0x100C goto
 *   0x100A wait one frame               0x110F wait for the callbacks that run after drawing
 *   0x2102 screen fade (kind: 2 in, 3 out; milliseconds), 0x2103 the same
 *   0x1104 wait for its end             0      end */
void* lbl_803880A0[] = {
    (void*)0x2003, (void*)"E_CCActor",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80185D08,
    (void*)0x200F, (void*)fn_80185D0C, /* sets the scene up; without the models it jumps to 2 */
    (void*)0x200F, (void*)fn_80185C8C, /* the music */
    (void*)0x00022102, (void*)500,
    (void*)0x1104,
    (void*)0x201A, (void*)fn_80186544, /* its end; a key jumps to 1 */
    (void*)0x100C,
    (void*)0x00011001,                 /* 1: skips the rest */
    (void*)0x00032102, (void*)133,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80186668, /* shows the unit after the change */
    (void*)0x100A,
    (void*)0x00022102, (void*)266,
    (void*)0x100C,
    (void*)0x1001,                     /* 0 */
    (void*)0x200F, (void*)fn_801866B0, /* the window with the stats */
    (void*)0x00021001,                 /* 2: the end */
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80185CA0, /* the music fades out */
    (void*)0x200F, (void*)fn_80186768, /* frees the scene */
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x200F, (void*)fn_80185D08,
    0,
};
#pragma pool_strings on
#endif

void fn_801868E8(CCUnit* unit, void* parent)
{
    ((CCScene*)fn_80081194(lbl_803880A0, parent))->unit = unit;
}

static inline BOOL CCProc_InMenu(CCProc* s)
{
    if (s != NULL) {
        switch (s->mode) {
        case 1:
        case 2:
        case 3:
        case 4:
            return TRUE;
        }
    }
    return FALSE;
}

void fn_80186920(CCProc* p)
{
    p->hasMap = fn_8013B9CC();
    p->inMenu = CCProc_InMenu((CCProc*)fn_80083B84(lbl_80388140));
    p->unk3C = 0;
    p->unk40 = 0;
    if (p->mode == 5) {
        lbl_803C8DA0[0xA1] = 1;
    }
}

void fn_801869B4(CCProc* p)
{
    p->savedFlag = lbl_804CB700 & 4;
    lbl_804CB700 |= 4;
}

void fn_801869D0(CCProc* p)
{
    if (p->savedFlag == 0) {
        lbl_804CB700 &= ~4;
    }
}

void fn_801869EC(CCProc* p)
{
    if (p->hasMap) {
        fn_80134E30();
    }
    ((CCScene*)fn_80081194(lbl_803880A0, p))->unit = p->unit;
}

void fn_80186A44(void)
{
    fn_80253EE4(0.0f, "SFX_FF_LEVEL_UP1");
    fn_80250D64(0.5f, 500.0f, 6);
}

void fn_80186A84(void)
{
    fn_80250D64(1.0f, 1000.0f, 6);
}

void fn_80186A94(Model* m)
{
    if (lbl_804CB5B8->getHeld() & 0xFFF0) {
        fn_800E4B20(m, -1);
        m->node->onUpdate = NULL;
    }
}

extern void* lbl_804CA4E0; /* "SID_HIGHER" */
extern BOOL fn_8011B77C(void* skills, void* id); /* is it in the list? */
extern Model* fn_800E3A10(const char* name, void* parent); /* spawn effect */
extern void fn_80068AFC(int ms);
extern void fn_80068A6C(int ms);
extern void fn_80068AB4(int ms);
extern s16 fn_80068CF8(void);
extern void fn_80134DB0(void);
extern void fn_80062598(void* sys, void* p);
extern void fn_8012D78C(void);
extern u8 lbl_803CAB38[];

static inline void SpawnClassChangeFx(CCUnit* unit, void* parent)
{
    if (unit != NULL) {
        fn_8011B77C(unit->job->skills, lbl_804CA4E0);
        Model* m = fn_800E3A10("EID_CLASSCHANGE1_F", parent);
        if (m != NULL) {
            m->node->onStart = fn_80186A44;
            m->node->onEnd = fn_80186A84;
            m->node->onUpdate = fn_80186A94;
            m->node->unk8 = 200;
        }
    }
}

void fn_80186AF0(CCUnit* unit, void* parent)
{
    SpawnClassChangeFx(unit, parent);
}

void fn_80186B88(CCProc* p)
{
    if (p->mode != 5) {
        SpawnClassChangeFx(p->unit, p);
    }
}

void fn_80186C30(void)
{
    fn_80068AFC(1000);
    fn_80068A6C(1000);
}

void fn_80186C5C(void)
{
    fn_80068AB4(1000);
}

void fn_80186C64(CCProc* p)
{
    if (p->hasMap) {
        p->unk40 = fn_80068CF8();
        fn_80134DB0();
        fn_80062598(lbl_803CAB38, p);
    }
    fn_8012D78C();
}

extern void fn_80062380(void* sys, void* p);
extern void fn_80062454(void* sys);
extern void fn_80068D34(int v);
extern void fn_801314E0(void);
extern void fn_8012D620(void);
extern void fn_8012D6B4(void);
extern void fn_8012DDBC(void);
extern void fn_8012D908(void);
extern void fn_801D3E68(void);
extern void fn_80058638(void);
extern void fn_801D3ED0(void);
extern void fn_8005868C(void);

void fn_80186CB8(CCProc* p)
{
    if (p->hasMap) {
        fn_80062380(lbl_803CAB38, lbl_803CAB38 + 0x914);
        fn_80134E30();
        fn_80062454(lbl_803CAB38);
        fn_80068D34(p->unk40);
        fn_801314E0();
    }
    switch (p->mode) {
    case 1:
    case 2:
    case 3:
    case 4:
        fn_8012D620();
        fn_8012D6B4();
        fn_8012DDBC();
        break;
    default:
        fn_8012D620();
        break;
    }
    fn_8012D908();
}

void fn_80186D4C(CCProc* p)
{
    switch (p->mode) {
    case 1:
    case 2:
        fn_801D3E68();
        break;
    case 3:
    case 4:
        fn_80058638();
        break;
    }
}

void fn_80186D7C(CCProc* p)
{
    switch (p->mode) {
    case 1:
    case 2:
        fn_801D3ED0();
        break;
    case 3:
    case 4:
        fn_8005868C();
        break;
    }
}

#if !TARGET_PC
#pragma pool_strings off
/* Script of the class change (commands: see lbl_803880A0) */
void* lbl_80388140[] = {
    (void*)0x2003, (void*)"E_CCProc",
    (void*)0x200F, (void*)fn_801869B4,
    (void*)0x2004, (void*)fn_801869D0,
    (void*)0x1104,
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80186920, /* sets it up */
    (void*)0x200F, (void*)fn_80186B88, /* the first effect, over what is on the screen */
    (void*)0x200F, (void*)fn_80186C30, /* the music fades out */
    (void*)0x00032102, (void*)266,
    (void*)0x1104,
    (void*)0x200F, (void*)fn_80186D4C, /* closes the menu */
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x200F, (void*)fn_80186C64, /* frees the map */
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x200F, (void*)fn_801869EC, /* the scene */
    (void*)0x100A,
    (void*)0x200F, (void*)fn_80186C5C, /* the music comes back */
    (void*)0x200F, (void*)fn_80186CB8, /* and the map */
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x200F, (void*)fn_80186D7C, /* and the menu */
    (void*)0x100A,
    (void*)0x110F,
    (void*)0x00022103, (void*)266,
    (void*)0x00021001,                 /* a label that no goto uses */
    0,
};
#pragma pool_strings on
#endif

static inline void StartClassChange(CCUnit* unit, void* parent, u8 mode)
{
    if (unit->job->next != NULL) {
        CCProc* p = (CCProc*)fn_80081194(lbl_80388140, parent);
        p->unit = unit;
        p->mode = mode;
    }
}

void fn_80186DAC(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 0);
}

void fn_80186DFC(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 2);
}

void fn_80186E4C(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 1);
}

void fn_80186E9C(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 4);
}

void fn_80186EEC(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 3);
}

void fn_80186F3C(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 5);
}

}
