/* Bonus experience tally (names guessed): a list of up to eight named awards
   gathered at the end of a chapter.
   The order of the stores after the first call depends on whether the compiler
   has already generated floating-point code when it gets to this function. In
   the original it had, although no function left before this one in the unit
   uses floats. bookExp gives that: a plain `static` helper is compiled where it
   stands and the compiler inlines it below on its own; as `static inline` it
   leaves no earlier code and the first store changes places with the handler's
   address.
   The file also has the other functions that use its string pool: three checks
   of the enemies on the map and fn_8008E290, which registers the checks as
   commands of the event scripts. */
#include "game/rJ_800799AC/types.h"

#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata, 0x803631E0 */

struct Save {
    u8 pad[0xba];
    s16 xba;
    int xbc;
};

struct Tally {
    char names[8][0x20]; /* 0x000 */
    int vals[8];         /* 0x100 */
    int seen;            /* 0x120 */
    int n;               /* 0x124 */
    int base;            /* 0x128 */

    /* fn_8008DB58 */
    int sum() {
        int s = 0;
        int i;
        for (i = 0; i < n; i++) {
            s += vals[i];
        }
        return s;
    }
};

/* A unit, as far as the checks look at it */
struct Unit {
    u8 pad0[0xe8];
    Unit* next;          /* 0xE8: in the list of its side */
    const char** person; /* 0xEC: starts with its ID, "PID_..." */
    const char** job;    /* 0xF0: starts with its ID, "JID_..." */
};
struct Team {
    Unit* head;
    Unit* tail;
    int n;
};

extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Tally lbl_803E4EF8;
extern Tally* lbl_804CB608;
#else
Tally lbl_803E4EF8;  /* the awards of the chapter; fn_8008E398 is its static initialiser */
Tally* lbl_804CB608; /* the same: where fn_8008DA3C adds an award */
#endif
extern Save lbl_803CAB38;
extern Team* lbl_804CB814; /* the units by side; 1: the enemies */

int fn_80062780(void* save);
int fn_8009EAB8(int cmd, int (*handler)(void*));
const char* fn_800D0864(const char* id);
char* strcpy(char*, const char*);
void fn_8006198C(void* save, f32 v);
int fn_8008D91C(void*);
}

/* Books the awards as experience. (Not force_active: the link drops the copy
   the compiler leaves, as it did in the original.) */
#pragma push
#pragma force_active off
static void bookExp(int total) {
    lbl_803CAB38.xbc = total;
    fn_8006198C(&lbl_803CAB38, total);
}
#pragma pop

extern "C" void fn_8008D75C(void) {
    Tally* t = &lbl_803E4EF8;
    t->base = fn_80062780(&lbl_803CAB38);
    t->n = 0;
    t->seen = 0;
    lbl_804CB608 = t;
    fn_8009EAB8(0xc, fn_8008D91C);
    if (lbl_803CAB38.xba != 0) {
        strcpy(t->names[t->n], fn_800D0864("MS_ACH_OTHER"));
        t->vals[t->n] = lbl_803CAB38.xba;
        t->n++;
        t->seen++;
    }
    bookExp(t->sum());
}

extern "C" {
int fn_80291188(const char*, const char*);                    /* strcmp */
void fn_800C3C3C(const char* name, void* func, int nargs);    /* registers a script command */
int fn_8008DA3C(int name, int value);
int fn_8008DD14(void);
int fn_8008DD28(void);
int fn_8008DD3C(int pid);
int fn_8008DF4C(void);
int fn_8008E07C(void);
int fn_8008E1B0(void);
int fn_8008E258(void);

/* EnemyMonkCheck: the number of enemies that are priests or bishops */
int fn_8008DDB0(void) {
    const char* jid;
    int n = 0;
    Unit* u = lbl_804CB814[1].head;
    while (u != NULL) {
        const char** job = u->job;
        u = u->next;
        jid = *job;
        if (fn_80291188(jid, "JID_PRIEST") == 0 || fn_80291188(jid, "JID_BISHOP") == 0
            || fn_80291188(jid, "JID_BISHOP/F") == 0) {
            n++;
        }
    }
    return n;
}

/* EnemySelfDefenceCheck: the number of enemies that are PID_12_SELFDEFENCE */
int fn_8008DE5C(void) {
    int n = 0;
    Unit* u = lbl_804CB814[1].head;
    while (u != NULL) {
        const char** person = u->person;
        u = u->next;
        if (fn_80291188(*person, "PID_12_SELFDEFENCE") == 0) {
            n++;
        }
    }
    return n;
}

/* EnemyTigerCheck: the number of enemies that are tigers */
int fn_8008DED4(void) {
    int n = 0;
    Unit* u = lbl_804CB814[1].head;
    while (u != NULL) {
        const char** job = u->job;
        u = u->next;
        if (fn_80291188(*job, "JID_TIGER") == 0) {
            n++;
        }
    }
    return n;
}

void fn_8008E290(void) {
    fn_800C3C3C("AchieveSet", (void*)fn_8008DA3C, 2);
    fn_800C3C3C("PlayerDeadCheck", (void*)fn_8008DD14, 0);
    fn_800C3C3C("EnemyDeadCheck", (void*)fn_8008DD28, 0);
    fn_800C3C3C("EnemyUnitCheckByPID", (void*)fn_8008DD3C, 1);
    fn_800C3C3C("EnemyMonkCheck", (void*)fn_8008DDB0, 0);
    fn_800C3C3C("EnemySelfDefenceCheck", (void*)fn_8008DE5C, 0);
    fn_800C3C3C("EnemyTigerCheck", (void*)fn_8008DED4, 0);
    fn_800C3C3C("PlayerEscapeCheck", (void*)fn_8008DF4C, 0);
    fn_800C3C3C("PlayerEscapeCount", (void*)fn_8008E07C, 0);
    fn_800C3C3C("ShooterBulletCheck", (void*)fn_8008E1B0, 0);
    fn_800C3C3C("GetDiedPlayerCount", (void*)fn_8008E258, 0);
}
}
