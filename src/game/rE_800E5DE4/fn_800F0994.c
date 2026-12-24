#include "game/rE_800E5DE4/evproc.h"
#include "game/rE_800E5DE4/u_800F002C.h"

/* Looks a name up in the (data-file) name table; returns index or -1. */
int fn_800F0994(char* name) {
    u16 n;
    NameEntry* e;
    int i;
    u8* rd = lbl_804CB7C0;
    n = fn_80109A2C(&rd);
    fn_80109A2C(&rd);
    e = (NameEntry*)rd;
    for (i = 0; i < n; i++, e++) {
        if (fn_80291188(e->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int fn_800F0A2C(int k) {
    switch (k) {
    case 4:
        return 5;
    case 6:
        return 7;
    case 9:
        return 10;
    case 11:
        return 12;
    case 14:
        return 15;
    case 16:
        return 17;
    case 19:
        return 20;
    case 20:
        return 21;
    case 21:
        return 22;
    case 22:
        return 23;
    }
    return -1;
}

NameEntry* fn_800F0AA8(int i) {
    u8* rd = lbl_804CB7C0;
    fn_80109A2C(&rd);
    fn_80109A2C(&rd);
    return (NameEntry*)rd + i;
}

u8* fn_800F0AF4(int i) {
    return lbl_804CB7BC + i * 0x14;
}

void
#if TARGET_PC
*
#endif
fn_800F0B04(void* p) {
#if TARGET_PC
    return fn_80076F54(p);
#else
    fn_80076F54(p);
#endif
}

/* Builds model/animation file paths into the static buffer lbl_803E8F98. */
char* fn_800F0B08(CharData* c, int k) {
    if (k < 0) {
        fn_80290DDC(lbl_803E8F98, "%s%s/pack.cmp", "ymu/", c->pid->name);
    } else {
        u8* rd = lbl_804CB7C4;
        fn_80109A2C(&rd);
        fn_80109A2C(&rd);
        fn_80290DDC(lbl_803E8F98, "%s%s/%s.pak", "ymu/", c->pid->name,
                    ((Entry8*)rd)[k].name);
    }
    return lbl_803E8F98;
}

char* fn_800F0BC8(CharData* c) {
    fn_80290DDC(lbl_803E8F98, "%s%s/body.gs", "ymu/", c->pid->name);
    return lbl_803E8F98;
}

char* fn_800F0C18(CharData* c) {
    fn_80290DDC(lbl_803E8F98, "%s%s/skeleton.g", "ymu/", c->pid->name);
    return lbl_803E8F98;
}

char* fn_800F0C68(CharData* c) {
    fn_80290DDC(lbl_803E8F98, "%s%s/%s.tpl", "ymu/", c->pid->name, c->unkC);
    return lbl_803E8F98;
}

u8 fn_800F1490(Tbl30* t, int i, int j) {
    return (t->rows + i * 0x30)[j + 0x18];
}

int fn_800F14A8(Flags16* f) {
    return f->flags & 1;
}

void fn_800F172C(void* a, Vec* v) {
    fn_800F15AC(a, v->x, v->y, v->z);
}

EvCmd* fn_800F1820(FxSpec* s, void* parent) {
    FxSlot* e;
    int i;
    char* name;
    EvCmd* c;
    if (!s) {
        return NULL;
    }
    e = s->slot;
    for (i = 0; i < 4; i++, e++) {
        /* (cast: next to its definition in fn_800F080C.c, fn_800F173C returns a u32) */
        name = (char*)fn_800F173C(e->id);
        if (name) {
            c = fn_800E3810(name, parent);
            if (c) {
                fn_800E48F0(c, 0, e->arg);
            }
            return c;
        }
    }
    return NULL;
}

