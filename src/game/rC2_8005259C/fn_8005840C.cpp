/* Create the sortie process with the given mode, unless the chapter's event flag says it has no scene.
 * Levers for the saved registers: the second flag test goes through nested wrapper inlines (their depth puts
 * its loop index above the name pointer), and the process comes from a conditional expression. */
#include "game/rC2_8005259C/base.h"
#include "game/rC2_8005259C/u_80057D44_str.h"
struct FlagTable { u8 pad[0x144]; const char* names[0x80]; u32 hashes[0x80]; u8 bits[0x10]; };
struct Opt { u8 pad[0x8c]; u8 b8c; };
struct Pr { u8 pad[0x40]; int a40; int a44; int a48; };
extern "C" {
extern FlagTable lbl_803CAB38;
extern u32 lbl_804CB700;
extern void* lbl_8037E248[];
u32 fn_80076D18(const char*);
int fn_80291188(const char*, const char*);
Opt* fn_8006074C(FlagTable*);
void* fn_80085708(const char*);
Pr* fn_80081194(void*, void*);
Pr* fn_80081050(void*, void*);
void fn_801E4094(Pr*);
}
static inline int flagFind(FlagTable* t, const char* name) {
    u32 h = fn_80076D18(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
static inline bool flagHas(FlagTable* t, const char* const& name) {
    if (name[0] == 0) {
        return false;
    }
    return flagFind(t, name) >= 0;
}
static inline bool flagTestBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return t->bits[i >> 3] & (1 << (i & 7));
}
static inline bool flagGetBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return flagTestBit(t, i);
}
static inline bool flagGet(FlagTable* t, const char* const& name) {
    if (name[0] == 0) {
        return false;
    }
    return flagGetBit(t, flagFind(t, name));
}
static inline bool sceneFlag(FlagTable* t) { return flagGet(t, STR_EVENT_ADVANCE); }
static inline bool sceneFlagSet(void) { return sceneFlag(&lbl_803CAB38); }
static inline bool noScene(void) { return sceneFlagSet(); }

static inline void procInit(Pr* p) {
    if (p) {
        fn_801E4094(p);
        p->a40 = 0;
        p->a44 = 0;
        p->a48 = 0;
    }
}

#pragma use_lmw_stmw on
extern "C" Pr* fn_8005840C(int mode, void* parent) {
    if (mode == 0) {
        return 0;
    }
    if (flagHas(&lbl_803CAB38, STR_EVENT_ADVANCE)) {
        if (noScene()) {
            if (fn_80085708("E_Event") == 0) {
                return 0;
            }
        }
    }
    Pr* p = parent ? fn_80081194(lbl_8037E248, parent) : fn_80081050(lbl_8037E248, parent);
    procInit(p);
    p->a40 = mode;
    return p;
}
