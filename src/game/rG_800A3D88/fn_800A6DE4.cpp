/* fn_800A6DE4: exact (round m3). The table index read goes through its own inline Id684 with a named local, which puts id in the original's register. */
#include "game/rG_800A3D88/types.h"
#include "game/rG_800A3D88/u_800A64AC.h"

// Asks for the camera files of one row of a camera list (FE10BCamList): all cameras of the group of every motion.
extern "C" {
int fn_80109A2C(u8**); /* reads one number of a table header; the first is the entry count */
void fn_80290DDC(char*, const char*, ...); /* sprintf */
u32 fn_8023F9F4(char*);
void fn_8023F1A0(char*, s32);

static inline u8* Data(u8* tbl) {
    u8* r = tbl;
    fn_80109A2C(&r);
    fn_80109A2C(&r);
    return r;
}

/* Inside an inline, the same reads only colour correctly as bare blocks. */
#define TBL_COUNT(n, tbl) { u8* r_ = tbl; n = (u16)fn_80109A2C(&r_); fn_80109A2C(&r_); }

struct Named4 {
    u8 pad[4];
    const char* name;
};

static inline char* MakePath(Named4* e, char* buf) {
    fn_80290DDC(buf, "xcam/%s.ga", e->name);
    if (fn_8023F9F4(buf) == 0x40000) {
        return NULL;
    }
    return buf;
}

struct RandSet {
    u8 pad[0xB];
    u8 n;
    u8* ids;
    u8* weights;
};

struct Lookups2 {
    u8 pad[8];
    s8* t[1];
};

static inline int Id684(s8** t, int j) {
    int id = (*t)[j];
    return id;
}
static inline RandSet* Get684(s8** t, int j) {
    int id = Id684(t, j);
    if (id < 0) {
        return NULL;
    }
    return (RandSet*)(Data(lbl_804CB684) + id * 0x14);
}

static inline Named4* Get680(RandSet* s, int j) {
    int v = s->ids[j];
    if (v < 0) {
        return NULL;
    }
    return (Named4*)(Data(lbl_804CB680) + v * 0xC);
}

#pragma push
#pragma use_lmw_stmw on
static inline void Inner(RandSet* s, char* buf) {
    int m = s->n;
    for (int j = 0; j < m; j++) {
        Named4* e = Get680(s, j);
        if (e != NULL) {
            if (MakePath(e, buf) != NULL) {
                fn_8023F1A0(buf, 0x40);
            }
        }
    }
}
void fn_800A6DE4(Lookups2* l, int i) {
    char buf[0x44];
    int n;
    TBL_COUNT(n, lbl_804CB67C);
    for (int c = 0; c < n; c++) {
        RandSet* s = Get684(&l->t[i], c);
        if (s != NULL) {
            Inner(s, buf);
        }
    }
}
#pragma pop
}
