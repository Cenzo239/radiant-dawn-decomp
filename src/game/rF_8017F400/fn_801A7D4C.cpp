/* The level up and class change windows: setup, the process scripts and the functions that open them. */
#include "game/rF_8017F400/u_801A7D34.h"

#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_8036D360) */

extern "C" {

class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual u32 held(); /* +0x48 */
};

class Snd {
public:
    virtual void v08(); virtual void v0C();
    virtual int isOk(); /* +0x10 */
    virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30();
    virtual void v34();
    virtual void fade(f32 a, f32 b); /* +0x38 */
};

typedef struct BsDiff {
    u8 pad[0xC];
    u8 v[10];
    u8 pad16[2];
} BsDiff;

typedef struct UNode {
    u8 pad[8];
    s16 x8;
    u8 padA[0x9C - 0xA];
    void* cb; /* 0x9C */
} UNode;

typedef struct UModel {
    u8 pad[0x30];
    UNode* node;
} UModel;

extern Pad* lbl_804CB5B8;
extern void memset(void* p, int v, u32 n);
extern void fn_801C6EAC(const char* a, const char* b, char* out);
extern void fn_8023F1A0(const char* path, int a);
extern u8 fn_8012246C(void* u);
extern u8 fn_801224BC(void* u);
extern u8 fn_8012250C(void* u);
extern u8 fn_8012255C(void* u);
extern u8 fn_801225AC(void* u);
extern u8 fn_801225FC(void* u);
extern u8 fn_8012264C(void* u);
extern u8 fn_8012269C(void* u);
extern u8 fn_8012401C(void* u);
extern u8 fn_801226EC(void* u);
extern void fn_80193404(BsDiff* out);
extern void* fn_80193198(void);
extern void* fn_8012486C(void* u);
extern void* fn_800C3FD0(void* a);
extern void fn_800C3EE0(void* a, int b);
extern int fn_800AE654(void);
extern int fn_8023F880(const char* path);
extern int fn_800C3F64(void* a);
extern void fn_800068A0(void* res, const char* path);
extern void* fn_800C6210(void* a, int b);
extern void fn_80083B78(void* p);
extern void fn_800E24F8(const char* s);
extern void fn_800E4B20(void* p, int a);
extern UModel* fn_800E3E38(const char* s, void* parent);
extern void fn_800E48AC(UModel* m, f32 x, f32 y, f32 z);
extern void fn_80253EE4(const char* s, f32 v);
extern Snd* fn_8024F3FC(int id);
extern void fn_801A7FDC(LevelUpProc* p);
extern void fn_800C429C(void* p);
extern void fn_80006A2C(void* p);
extern void fn_80078E24(void* p);
extern void* fn_80078CCC(u32 size, const char* tag, int arg);
extern LevelUpProc* fn_80081194(void* cls, void* parent);
extern void fn_803080DC(int x, int y, int w, int h); /* GXSetScissor */

/* draw callback of both windows: clips what follows to a rectangle */
void fn_801A7D34(void* unused, s16* r) {
    fn_803080DC(r[0], r[1], r[2], r[3]);
}

void fn_801A7D4C(LevelUp* d) {
    char path[0x60];
    BsDiff diff;
    u8* unit = d->unit;
    d->flags = 0;
    d->state = 0;
    d->step = 0;
    d->timer = 0;
    d->alpha = 0;
    d->job = *(u8**)(unit + 0xF0);
    d->open = 1.0f;
    d->unk6C = 0;
    memset(d->mark, 0, 0xC8);
    fn_801C6EAC("window/level/level", ".cms", path);
    fn_8023F1A0(path, 0);
    d->level = unit[0xFE];
    d->stat[0] = fn_8012246C(unit);
    d->stat[1] = fn_801224BC(unit);
    d->stat[2] = fn_8012250C(unit);
    d->stat[3] = fn_8012255C(unit);
    d->stat[4] = fn_801225AC(unit);
    d->stat[5] = fn_801225FC(unit);
    d->stat[6] = fn_8012264C(unit);
    d->stat[7] = fn_8012269C(unit);
    d->stat[8] = fn_8012401C(unit);
    d->stat[9] = fn_801226EC(unit);
    fn_80193404(&diff);
    d->gain[0] = diff.v[0];
    d->gain[1] = diff.v[1];
    d->gain[2] = diff.v[2];
    d->gain[3] = diff.v[3];
    d->gain[4] = diff.v[4];
    d->gain[5] = diff.v[5];
    d->gain[6] = diff.v[6];
    d->gain[7] = diff.v[7];
    d->gain[8] = diff.v[8];
    d->gain[9] = diff.v[9];
    d->scale[0] = 1.0f;
    d->scale[1] = 1.0f;
    d->scale[2] = 1.0f;
    d->scale[3] = 1.0f;
    d->scale[4] = 1.0f;
    d->scale[5] = 1.0f;
    d->scale[6] = 1.0f;
    d->scale[7] = 1.0f;
    d->scale[8] = 1.0f;
    d->scale[9] = 1.0f;
    d->levelTime[0] = 0;
    d->levelTime[1] = 0;
    d->levelTime[2] = 0;
    if (fn_80193198() != NULL) {
        d->faceName = fn_8012486C(fn_80193198());
    } else {
        d->faceName = fn_8012486C(d->unit);
    }
    fn_800C3EE0(fn_800C3FD0(d->faceName), 0);
    if (fn_800AE654() != 0) {
        d->sound = 3;
    } else {
        d->sound = 0;
    }
}

void fn_801A7F4C(LevelUpProc* p) {
    LevelUp* d = p->d;
    char path[0x60];
    fn_801C6EAC("window/level/level", ".cms", path);
    if (fn_8023F880(path) != 0) {
        if (fn_800C3F64(fn_800C3FD0(d->faceName)) != 0) {
            fn_800068A0(&d->arch, path);
            d->face = fn_800C6210(d->faceName, 0);
            fn_80083B78(p);
        }
    }
}

void fn_801A9DAC(void) {
    fn_800E24F8("EID_LEVELUP");
    fn_800E24F8("EID_STATUS");
    fn_800E24F8("EID_ARROW2");
}

void fn_801A9DF0(UModel* m) {
    if (lbl_804CB5B8->held() & 0xFFF0) {
        fn_800E4B20(m, -1);
        m->node->cb = NULL;
    }
}

void fn_801A9E4C(LevelUpProc* p) {
    LevelUp* d = p->d;
    UModel* m;
    fn_801A7D4C(d);
    m = fn_800E3E38("EID_LEVELUP", p);
    fn_800E48AC(m, 304.0f, 224.0f, 0.0f);
    m->node->x8 = 10;
    m->node->cb = (void*)fn_801A9DF0;
    fn_80253EE4("SFX_FF_LEVEL_UP1", 0.0f);
    {
        Snd* snd = fn_8024F3FC((s8)d->sound);
        if (snd != NULL && snd->isOk() != 0) {
            snd->fade(0.5f, 50.0f);
        }
    }
    d->arch = NULL;
}

void fn_801A9F34(LevelUpProc* p) {
    fn_801A7FDC(p);
}

void fn_801A9F38(LevelUpProc* p) {
    LevelUp* d = p->d;
    Snd* snd = fn_8024F3FC((s8)d->sound);
    if (snd != NULL && snd->isOk() != 0) {
        snd->fade(1.0f, 1000.0f);
    }
    if (d->face != NULL) {
        fn_800C429C(d->face);
    }
    if (d->arch != NULL) {
        fn_80006A2C(&d->arch);
    }
    fn_80078E24(d);
}

void fn_801A9FE0(LevelUpProc* p) {
    LevelUp* d = p->d;
    fn_801A7D4C(d);
    d->arch = NULL;
}

void fn_801AA018(LevelUpProc* p) {
    fn_801A7FDC(p);
}

void fn_801AA01C(LevelUpProc* p) {
    LevelUp* d = p->d;
    if (d->face != NULL) {
        fn_800C429C(d->face);
    }
    if (d->arch != NULL) {
        fn_80006A2C(&d->arch);
    }
    fn_80078E24(d);
}

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_80388F9C[];
extern void* lbl_80388FD8[];
#else
#pragma push
#pragma pool_strings off /* the names of the processes are objects of their own, in front of the pool */

/* The processes (format: rJ_800799AC/NOTES.md). The lower half of a command word is its opcode, the upper half its
 * argument:
 *   0x2003 name of the process          0x2004 call when the process ends
 *   0x100A wait one frame               0x200F call
 *   0x1110 wait for the file reads      0x201A call every frame, until fn_80083B78
 *   0x1104 wait for the end of a fade   0      end */
void* lbl_80388F9C[] = {
    (void*)0x2003, (void*)"E_LevelUp",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801A9DAC, /* asks for the effect files */
    (void*)0x1110,
    (void*)0x2004, (void*)fn_801A9F38,
    (void*)0x200F, (void*)fn_801A9E4C, /* sets the window up, shows "level up" */
    (void*)0x201A, (void*)fn_801A7F4C, /* waits for the pictures */
    (void*)0x201A, (void*)fn_801A9F34, /* the window */
    0,
};
void* lbl_80388FD8[] = {
    (void*)0x2003, (void*)"E_ClsChg",
    (void*)0x100A,
    (void*)0x200F, (void*)fn_801A9FE0,
    (void*)0x2004, (void*)fn_801AA01C,
    (void*)0x201A, (void*)fn_801A7F4C,
    (void*)0x201A, (void*)fn_801AA018,
    (void*)0x1104,
    0,
};
#pragma pop
#endif

void fn_801AA070(void* unit, void* parent) {
    LevelUpProc* p = fn_80081194(lbl_80388F9C, parent);
    p->d = (LevelUp*)fn_80078CCC(0x14C, "", 0);
    p->d->unit = (u8*)unit;
    p->d->mode = 0;
}

void fn_801AA0DC(void* unit, void* parent) {
    LevelUpProc* p = fn_80081194(lbl_80388FD8, parent);
    p->d = (LevelUp*)fn_80078CCC(0x14C, "", 0);
    p->d->unit = (u8*)unit;
    p->d->mode = 1;
}

void fn_801AA148(void* unit, void* parent) {
    LevelUpProc* p = fn_80081194(lbl_80388FD8, parent);
    p->d = (LevelUp*)fn_80078CCC(0x14C, "", 0);
    p->d->unit = (u8*)unit;
    p->d->mode = 2;
}

}
