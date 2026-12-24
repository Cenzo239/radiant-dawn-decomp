/* The process "BaseConversationProc" (0x48 bytes), the conversations of the base: the short functions its script calls.
   The long ones are in fn_80241BF0.cpp, fn_80241F3C.cpp, fn_8024212C.cpp and fn_80242664.cpp, the script is in
   fn_80242850.cpp. Field names are guesses. */
#include "game/rS_8023FD30/types.h"
#include "game/rS_8023FD30/talk_proc.h"

/* A conversation of the list, slots by vtable offset (TalkItem of talk_list.h) */
class TalkItem {
public:
    virtual void v08();
    virtual const char* v0C(); /* message id of its name */
    virtual int v10();
    int kind;
    struct { u8 pad[4]; void* a; void* b; }* info;
};
class VData {
public:
    u8 pad00[0x40];
    virtual void destroy(int);
};
struct TalkProc {
    u8 pad00[0x18];
    void* v18; /* parent process */
    u8 pad1C[0x40 - 0x1C];
    void* vt;
    void* v44;
};
/* The widgets of the scene that fn_801E5640 finds by id: 0x80 title strip, 0x81 list, -0x1000 help bar */
struct Widget {
    u8 pad00[0x40];
    const char* title; /* title strip: message id of the text */
    u8 pad44[0x64 - 0x44];
    const char* help; /* help bar: message id of the text */
};
struct YesNoMenu {
    u8 pad00[8];
    s16 x;
    s16 y;
    u8 pad0C[0x24 - 0xC];
    u8 v24;
};

extern "C" {
extern u8 lbl_803CA870[];
Widget* fn_801E5640(void*, s32, s32);
TalkItem* fn_80240868(void*); /* the item under the cursor of the list */
const char* fn_800D0864(const char* id);
void fn_800D0B38(s32, const char*);
#if TARGET_PC
FE10_PROTO YesNoMenu* fn_801E041C(p32arg, p32arg);
#else
YesNoMenu* fn_801E041C(s32, s32);
#endif
void fn_800D5448(YesNoMenu*, void*, s32);
void fn_80083DC4(void*, s32); /* goto label */
BOOL fn_80058718(void);
BOOL fn_8002460C(void);
void fn_801D237C(void*);
void* fn_800D4228(const char*);
void fn_800893C4(void* proc);
void fn_801E5860(void);
void* fn_8010B1D8(void*);
void fn_800A0BE8(void*, void*, s32, void*);
#if TARGET_PC
FE10_PROTO ptr32<void> fn_80068CF8(void);
#else
void* fn_80068CF8(void);
#endif
BOOL fn_80068D74(void);
void fn_80068D34(s32);
void fn_80068C58(void);
#if TARGET_PC
FE10_PROTO void fn_800A0998(ptr32<const void>, void*);
#else
void fn_800A0998(void*, void*);
#endif

/* At the end of the process */
void fn_80241ED0(VData* d) {
    d->destroy(-1);
}

void fn_802420CC(void* p) {
    Widget* o = fn_801E5640(p, 0x80, 0);
    o->title = "MESS_INFO_ASK_WHOM";
    const char* s = "MESS_INFO_HELP01";
    Widget* q = fn_801E5640(p, -0x1000, 0);
    if (q != 0) {
        q->help = s;
    }
}

void fn_80242430(void* self) {
    Widget* a = fn_801E5640(self, 0x81, 0);
    Widget* b = fn_801E5640(self, 0x80, 0);
    fn_800D0B38(0, fn_800D0864(fn_80240868(a)->v0C()));
    b->title = "MESS_INFO_CONFIRM";
    YesNoMenu* w = fn_801E041C(0, 0);
    w->x = 0x180;
    w->y = 0x1B;
    w->v24 = 1;
    fn_800D5448(w, self, 0);
    const char* h = "MESS_INFO_HELP02";
    Widget* c = fn_801E5640(self, -0x1000, 0);
    if (c) {
        c->help = h;
    }
}

/* The answer to the question */
void fn_80242514(void* p) {
    switch (lbl_803CA870[0xC]) {
    case 0x80:
        break;
    case 0x81:
        fn_80083DC4(p, 6);
        break;
    }
}
}

static inline void rel(void* a, void* b, void* self) {
    fn_800A0BE8(fn_8010B1D8(a), fn_8010B1D8(b), 3, self);
}
extern "C" {
void fn_8024253C(TalkProc* self) {
    TalkItem* t = fn_80240868(fn_801E5640(self, 0x81, 0));
    if (fn_80058718() == 0 && fn_8002460C() == 0) {
        fn_801D237C(self->v18);
    } else {
        void* proc = fn_800D4228("RID_SALLY_BGMASK");
        if (proc) {
            fn_800893C4(proc);
        }
    }
    fn_801E5860();
    switch (t->kind) {
    case 0: {
        rel(t->info->a, t->info->b, self);
        break;
    }
    case 1:
        self->v44 = fn_80068CF8();
        if (t->v10() == 0 && fn_80068D74() == 0) {
            fn_80068D34(0);
        } else {
            fn_80068C58();
        }
        fn_800A0998(t->info, self);
        break;
    }
}
}
