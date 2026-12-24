/* Skill records: who can have a skill, 80119DC8..8011A054. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off
#pragma use_lmw_stmw on

extern "C" {

extern char* strchr(const char*, int);
extern void fn_8010E41C(void*, int);
extern void* fn_801059B0(void);
extern int fn_8010536C(void*, void*);
extern void* fn_8010B228(void*);
extern int fn_8012C9BC(void*, void*);
extern int fn_80127650(void*, void*);

/* Condition list: flag + value pairs (+0x1F/+0x20/+0x21 counts). */
struct CondE {
    u8 flag;
    u8 pad[3];
    void* val;
};

struct CondS {
    u8 pad0[0x18];
    void* unk18;
    u8 pad1C[3];
    u8 unk1F;
    u8 n20;
    u8 n21;
    u8 pad22[2];
    CondE* e24;
    CondE* e28;
};

int fn_80119DC8(CondS* s, void* x) {
    int i;
    if (s->unk1F == 0) {
        return 0;
    }
    if (s->n20 == 0) {
        return 0;
    }
    for (i = 0; i < s->n20; i++) {
        if (s->e24[i].flag) {
            if (fn_80127650(x, s->e24[i].val)) {
                return 0;
            }
        } else {
            if (!fn_80127650(x, s->e24[i].val)) {
                return 0;
            }
        }
    }
    if (s->n21 == 0) {
        return 1;
    }
    for (i = 0; i < s->n21; i++) {
        if (s->e28[i].flag) {
            if (!fn_80127650(x, s->e28[i].val)) {
                return 1;
            }
        } else {
            if (fn_80127650(x, s->e28[i].val)) {
                return 1;
            }
        }
    }
    return 0;
}

struct Unit {
    u8 pad0[0xEC];
    void* ec;
    u8 padF0[4];
    u8* f4;
    u8 padF8[0x3F0 - 0xF8];
};

extern Unit* lbl_804CB810;

static inline Unit* UnitGet(int id) {
    id = (u8)id;
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}

int fn_80119F24(CondS* s, void* x) {
    int r;
    if (!fn_80119DC8(s, x)) {
        return 0;
    }
    r = 1;
    if (s->unk18) {
        u8 tbl[4];
        int i;
        r = 0;
        fn_8010E41C(tbl, 4);
        for (i = 1; i <= 0xfe; i++) {
            Unit* u = UnitGet(i);
            if (u->ec && tbl[u->f4[8]]) {
                if ((s8)fn_8012C9BC(u, fn_8010B228(s->unk18)) >= 0) {
                    r = 1;
                    break;
                }
            }
        }
        if (!r && fn_801059B0()) {
            if (fn_8010536C(fn_801059B0(), s->unk18) >= 0) {
                r = 1;
            }
        }
    }
    return r;
}

char* fn_8011A028(char* const* p) {
    return strchr(*p, '_') + 1;
}

}
