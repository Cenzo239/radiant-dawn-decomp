// Battle character: load the model files named by its data entry, then start a ripple process for each foot bone.
// Register levers: the first lookup is written in place and keeps fn_8000F3D4's result in a local of its own (found)
// before copying it to bone. Assigned straight from the call, bone takes the rank of the call's temporary and is
// coloured among the hoisted addresses; with the lookup in an inline it is coloured before i. Declaration order sets
// the other saved registers; name2 and name are declared last, which gives them r18 and r31.
#include "game/rG_800A3D88/types.h"
#include "game/rG_800A3D88/u_800AF120.h"

extern "C" {
struct Bone { u8 p[0xC]; u32 mC; u8 p10[0xEC - 0x10]; u32 ec; };
struct MdlB { u32 flags; u8 p4[0x88 - 4]; void* m88; };
struct Data { u8 p[4]; const char* name; };
struct ChrL {
    u8 p[0x30];
    MdlB* mdl;
    void* m34;
    u8 p38[0x50 - 0x38];
    u32 m50;
    u8 p54[0x60 - 0x54];
    u8 m60;
    u8 p61[0x78 - 0x61];
    Data* data;
};
// Ripple process (TrailP in fn_800AFC3C.cpp): m3c number of foot bones, m44/m48 lower and upper foot distance,
// m50 foot index, m52 ripple interval, m54 ripple count, m56 bone id.
struct Ripple {
    u8 p[0x30];
    void* ev;
    ChrL* chr;
    int m38;
    s8 m3c;
    u8 p3d[0x44 - 0x3D];
    f32 m44, m48;
    u8 p4c[4];
    s16 m50, m52, m54;
    u16 m56;
};
extern const char* lbl_80382538[6]; // names of the bones that leave marks (fn_800AFC3C.cpp)
extern void* lbl_80382550[9];       // script of the ripple process (fn_800AFC3C.cpp)
long long OSGetTime();
int fn_80290DDC(char*, const char*, ...);
int fn_8023F9F4(const char*);
void fn_800B2710(ChrL*);
void* fn_8023F1A4(const char*, int);
MdlB* fn_80006E1C();
void fn_80009214(MdlB*, const char*, int);
void fn_80009274(MdlB*, const char*, int);
void fn_80006F20(MdlB*);
void fn_80009C7C(MdlB*, int);
void fn_80008F64(MdlB*, int);
void* fn_80007F3C(MdlB*);
void fn_80014E24(void*, const char*, void*, int);
void fn_800B053C(void*, void*);
void fn_800B0554(void*, void*);
void fn_800B0340(void*);
void fn_80008F54(MdlB*, int);
void fn_80008F5C(MdlB*, int);
void* fn_800A7460(Data*, const char*);
f32 fn_800A7370(Data*, const char*);
u8 fn_8001E044(f32);
void* fn_800AAD2C();
int fn_80007630(MdlB*, const char*);
void* fn_80007EE4(MdlB*);
Bone* fn_8000F3D4(void*, int);
Ripple* fn_80081050(void*, void*);
f32 fn_800A84A4(const char*);
void fn_800AFC3C(Ripple*);
void fn_800B33F4(ChrL*, int);
static inline const char* FootName(int i, const char** name) {
    if (i < 0 || i >= 6) return NULL;
    return *name;
}
static inline Bone* FindBone(ChrL* c, const char* name, int& id) {
    id = fn_80007630(c->mdl, name);
    if (id < 0) return NULL;
    return fn_8000F3D4(fn_80007EE4(c->mdl), id);
}
static inline BOOL PackExists(ChrL* c, char* buf) {
    if (c->data == NULL) return 0;
    fn_80290DDC(buf, "zu/%s/pack.cmp", c->data->name);
    return fn_8023F9F4(buf) != 0x40000;
}
#pragma use_lmw_stmw on
int fn_800B1120(ChrL* c) {
    char buf[0x40];
    int i;
    Bone* bone;
    Bone* found;
    int id;
    Ripple* rip;
    int id2;
    u32 boneId;
    int n;
    int j;
    int id3;
    Bone* range;
    void* ev;
    const char** name2;
    const char** name;

    OSGetTime();
    if (c->data == NULL) return 0;
    if (!PackExists(c, buf)) return 0;
    fn_800B2710(c);
    c->m34 = fn_8023F1A4(buf, c->m50 & 0x4000000 ? 0x20 : 0x40);
    c->mdl = fn_80006E1C();
    c->mdl->flags |= 0x800;
    c->mdl->flags |= 0x40000;
    fn_80290DDC(buf, "zu/%s/body.gs", c->data->name);
    fn_80009214(c->mdl, buf, c->m50 & 0x4000000 ? 0x20 : 0x40);
    fn_80290DDC(buf, "zu/%s/skeleton.g", c->data->name);
    fn_80009274(c->mdl, buf, c->m50 & 0x4000000 ? 0x20 : 0x40);
    fn_80006F20(c->mdl);
    fn_80009C7C(c->mdl, 0x100);
    fn_80008F64(c->mdl, 0xFF);
    fn_80014E24(fn_80007F3C(c->mdl), 0, fn_800B053C, 2);
    fn_80014E24(fn_80007F3C(c->mdl), 0, fn_800B0554, 4);
    c->mdl->m88 = c;
    fn_80014E24(fn_80007F3C(c->mdl), "eyema", fn_800B0340, 2);
    fn_80008F54(c->mdl, 0x87);
    fn_80008F5C(c->mdl, 2);
    if (fn_800A7460(c->data, STR_LEFT_HANDED)) c->m50 |= 2;
    else c->m50 &= ~2;
    c->m60 = fn_8001E044(fn_800A7370(c->data, STR_BLINK_RATE));
    ev = fn_800AAD2C();
    if (ev != NULL) {
        for (name = lbl_80382538, i = 0; i < 6; i++, name++) {
            id = fn_80007630(c->mdl, FootName(i, name));
            if (id < 0) {
                bone = NULL;
            } else {
                found = fn_8000F3D4(fn_80007EE4(c->mdl), id);
                bone = found;
            }
            if (bone != NULL) {
                rip = fn_80081050(lbl_80382550, c);
                boneId = bone->ec >> 20;
                rip->ev = ev;
                rip->chr = c;
                rip->m44 = fn_800A84A4(STR_FOOT_LOW);
                rip->m48 = fn_800A84A4(STR_FOOT_HIGH);
                rip->m54 = (int)fn_800A84A4(STR_RIPPLE_COUNT);
                rip->m52 = (int)fn_800A84A4(STR_RIPPLE_INTERVAL);
                rip->m56 = boneId;
                n = 0;
                for (name2 = lbl_80382538, j = 0; j < 6; j++, name2++) {
                    if (FindBone(c, FootName(j, name2), id2) != NULL) n++;
                }
                rip->m3c = n;
                rip->m50 = i;
                rip->m38 = 0;
                fn_800AFC3C(rip);
            }
        }
    }
    range = FindBone(c, "range", id3);
    if (range != NULL) range->mC |= 0x20000000;
    fn_800B33F4(c, 0);
    OSGetTime();
    return 1;
}
}
