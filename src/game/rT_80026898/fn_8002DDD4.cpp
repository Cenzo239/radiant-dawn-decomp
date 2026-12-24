/* fn_8002DDD4: static constructor of the battle context lbl_803C8E80 (the attacker, the defender and a third unit).
   Exact. Hand-written stand-in for the compiler's __sinit: each unit is built by one inline constructor taking a
   reference to a local pointer. fn_8028BFD8 is __construct_array.

   The file also holds the data that the original source (.text 0x80026898-0x8002E3D4) defines with it: the class table of
   the flag sets and the variables. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
#include "game/rT_80026898/u_80026898.h"

extern "C" {
extern void fn_80111B34(void*);
extern void fn_80111C24(void*, int);
extern void fn_8028BFD8(void*, void*, void*, u32, u32);
extern void fn_80129150(void*);
extern void fn_8002E3D4(void*);
extern void fn_8002E26C(void*, int);
extern void __register_global_object(void*, void*, void*);

#if TARGET_PC /* the port takes the data objects from the dtk split */
extern FlagSetVt lbl_80379438;
extern DtorRecord lbl_803C8E70;
extern BattleContext lbl_803C8E80;
#else

/* ---- .data 0x80379438-0x80379448: class of the four flag sets of a unit. Both functions are inline in the original, so
   the table is weak: every constructor of a unit (here, fn_8012E264 and fn_80185D0C) reaches it by name. */
void fn_8002E1C4(void);
void fn_8002E1D8(void);
__declspec(weak) FlagSetVt lbl_80379438 = { 0, 0, fn_8002E1C4, fn_8002E1D8 };

/* ---- .bss 0x803C8E70-0x803CA4C8 */
DtorRecord lbl_803C8E70;    /* of the context */
BattleContext lbl_803C8E80;

#endif

/* Inline constructors */
static inline void skillCtor(SkillSlot* s) {
    s->skill = 0;
    s->kind = 2;
    s->flags = 0;
    if (s->skill) {
        s->flags |= s->skill[0x20] == 0 ? 1 : 0;
    }
}

static inline void unitCtor(BattleUnit* const& p) {
    u32 z = 0;
    p->u.spriteFlags = z;
    p->u.flags = z;
    p->u.stat[7] = z;
    p->u.stat[6] = z;
    p->u.stat[5] = z;
    p->u.stat[4] = z;
    p->u.stat[3] = z;
    p->u.stat[2] = z;
    p->u.stat[1] = z;
    p->u.stat[0] = z;
    p->u.x121[7] = z;
    p->u.x121[6] = z;
    p->u.x121[5] = z;
    p->u.x121[4] = z;
    p->u.x121[3] = z;
    p->u.x121[2] = z;
    p->u.x121[1] = z;
    p->u.x121[0] = z;
    {
        SkillSlot* s = p->u.skills;
        do {
            skillCtor(s);
            s++;
        } while (s < (SkillSlot*)p->u.items);
    }
    fn_8028BFD8(p->u.items, (void*)fn_80111B34, (void*)fn_80111C24, sizeof(ItemSlot), 7);
    p->u.battles = 0;
    p->u.talked.vt = &lbl_80379438;
    p->u.talkA.vt = &lbl_80379438;
    p->u.talkB.vt = &lbl_80379438;
    p->u.talkC.vt = &lbl_80379438;
    p->u.kills = 0;
    p->u.chapterKills = 0;
    p->u.steps = 0;
    p->u.x38A = 0;
    p->u.x38C = 0;
    p->u.chapter = 0;
    p->u.chapters = 0;
    fn_80129150(&p->u.last);
    fn_80111B34(&p->weapon);
    fn_80111B34(&p->equipped);
    p->effects = 0;
    p->statGain[7] = 0;
    p->statGain[6] = 0;
    p->statGain[5] = 0;
    p->statGain[4] = 0;
    p->statGain[3] = 0;
    p->statGain[2] = 0;
    p->statGain[1] = 0;
    p->statGain[0] = 0;
    fn_8002E3D4(p);
}

void fn_8002DDD4(void) {
    BattleContext* b = &lbl_803C8E80;
    BattleUnit* attacker = b->units;
    unitCtor(attacker);
    BattleUnit* defender = &b->units[1];
    unitCtor(defender);
    BattleUnit* third = &b->units[2];
    unitCtor(third);
    b->flags = 0;
    __register_global_object(&lbl_803C8E80, (void*)fn_8002E26C, &lbl_803C8E70);
}
}
