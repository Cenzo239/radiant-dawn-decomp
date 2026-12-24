/* Skill ids; name, help text and article of a skill; a skill slot from the save, 8011A054..8011A36C. */
#include "game/rH_80112B48/types.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
#pragma pool_strings on
#pragma readonly_strings on /* the ids and the string pool (lbl_80368F70) are .rodata */

extern "C" {

extern char* fn_800D0864(void*);
extern void* fn_8010B228(void*);
extern void* fn_8010B22C(int);
extern void* fn_8010B23C(void*);
extern void* fn_802447A0(void*, int);
extern u8* fn_8024BC94(void);
extern u8* fn_8024BCA0(void);
#if TARGET_PC
extern FE10_PROTO char* fn_8010B384(int, ptr32<const void>);
#else
extern char* fn_8010B384(int, void*);
#endif
extern void* lbl_804CBFC8;

/* Reader for saves: +4 is the cursor. */
struct Reader {
    u8 pad0[4];
    u8* cur;
};

extern int fn_8008A1A0(Reader*);
extern int fn_8008A1B4(Reader*);

#if !TARGET_PC /* the port takes the data objects from the dtk split */
/* The ids of the skills the code asks for by name; the rest of the game passes these variables to fn_8010B23C (skill
   record of an id), fn_8011B77C (is it in a skill list) and their like. Proposed names: those of the strings. Each
   string is an object of its own, not part of the pool of the functions below. */
#pragma push
#pragma pool_strings off
const char* lbl_804CA4D8 = "SID_HERO";
const char* lbl_804CA4DC = "SID_FEMALE";
const char* lbl_804CA4E0 = "SID_HIGHER";
const char* lbl_804CA4E4 = "SID_HIGHEST";
const char* lbl_804CA4E8 = "SID_ANIMALIZE";
const char* lbl_804CA4EC = "SID_LYCANTHROPE";
const char* lbl_804CA4F0 = "SID_FIXEDBEAST";
const char* lbl_804CA4F4 = "SID_FIXEDHALFBEAST";
const char* lbl_804CA4F8 = "SID_BOSS";
const char* lbl_804CA4FC = "SID_FINALBOSS";
const char* lbl_804CA500 = "SID_FLY";
const char* lbl_804CA504 = "SID_MAGE";
const char* lbl_804CA508 = "SID_VILLAGEDESTROY";
const char* lbl_804CA50C = "SID_CLIMBER";
const char* lbl_804CA510 = "SID_SHOOT";
const char* lbl_804CA514 = "SID_KEYFREE";
const char* lbl_804CA518 = "SID_KEY50";
const char* lbl_804CA51C = "SID_THUNT";
const char* lbl_804CA520 = "SID_WARPMOVE";
const char* lbl_804CA524 = "SID_QUICKWARP";
const char* lbl_804CA528 = "SID_EXPANDRANGEO_1";
/* a weapon type each: the skill gives rank 1 in it (fn_8012C448) or, for the ballista, allows it (fn_8012ADC8) */
const char* lbl_804CA52C = "SID_EQSWORD";
const char* lbl_804CA530 = "SID_EQLANCE";
const char* lbl_804CA534 = "SID_EQAXE";
const char* lbl_804CA538 = "SID_EQBOW";
const char* lbl_804CA53C = "SID_EQBALLISTA";
const char* lbl_804CA540 = "SID_EQKNIFE";
const char* lbl_804CA544 = "SID_EQBLOW";
const char* lbl_804CA548 = "SID_EQLIGHT";
const char* lbl_804CA54C = "SID_EQDARK";
const char* lbl_804CA550 = "SID_EQROD";
/* needed by the items with the flag of the same letter (fn_8012ADC8); the last one bars its items */
const char* lbl_804CA554 = "SID_EQ_A";
const char* lbl_804CA558 = "SID_EQ_B";
const char* lbl_804CA55C = "SID_EQ_C";
const char* lbl_804CA560 = "SID_EQ_D";
const char* lbl_804CA564 = "SID_EQ_E";
const char* lbl_804CA568 = "SID_EQ_F";
const char* lbl_804CA56C = "SID_EQ_G";
const char* lbl_804CA570 = "SID_EQ_H";
const char* lbl_804CA574 = "SID_EQ_I";
const char* lbl_804CA578 = "SID_EQ_REVA";
/* states and properties */
const char* lbl_804CA57C = "SID_WEAK_A";
const char* lbl_804CA580 = "SID_AHIMSA";
const char* lbl_804CA584 = "SID_CRITRISE";
const char* lbl_804CA588 = "SID_INVINCIBILITY";
const char* lbl_804CA58C = "SID_IMMORTAL";
const char* lbl_804CA590 = "SID_ABSGUARD";
const char* lbl_804CA594 = "SID_EVENT_CC";
const char* lbl_804CA598 = "SID_LIVE_PARTY";
const char* lbl_804CA59C = "SID_ONMAP";
const char* lbl_804CA5A0 = "SID_MIDDLE";
const char* lbl_804CA5A4 = "SID_LARGE";
const char* lbl_804CA5A8 = "SID_LOOKSCHANGE";
const char* lbl_804CA5AC = "SID_AURA_YUNE";
const char* lbl_804CA5B0 = "SID_TRI_A";
const char* lbl_804CA5B4 = "SID_TRI_B";
const char* lbl_804CA5B8 = "SID_CANTO";
const char* lbl_804CA5BC = "SID_TACKLE";
const char* lbl_804CA5C0 = "SID_STEAL";
const char* lbl_804CA5C4 = "SID_GALLDRER";
const char* lbl_804CA5C8 = "SID_CRITUP5";
const char* lbl_804CA5CC = "SID_CRITUP10";
const char* lbl_804CA5D0 = "SID_CRITUP15";
const char* lbl_804CA5D4 = "SID_CRITUP20";
const char* lbl_804CA5D8 = "SID_CRITUP25";
const char* lbl_804CA5DC = "SID_AURA";
const char* lbl_804CA5E0 = "SID_KING";
/* the class skills that go off in battle; fn_8003065C takes these 18 away together */
const char* lbl_804CA5E4 = "SID_AETHER";
const char* lbl_804CA5E8 = "SID_ASTRA";
const char* lbl_804CA5EC = "SID_CRUSH";
const char* lbl_804CA5F0 = "SID_COLOSSUS";
const char* lbl_804CA5F4 = "SID_DEADEYE";
const char* lbl_804CA5F8 = "SID_LUNA";
const char* lbl_804CA5FC = "SID_LUNA2";
const char* lbl_804CA600 = "SID_LETHALITY";
const char* lbl_804CA604 = "SID_BANE";
const char* lbl_804CA608 = "SID_FLARE";
const char* lbl_804CA60C = "SID_AURORAL";
const char* lbl_804CA610 = "SID_SOL";
const char* lbl_804CA614 = "SID_STUN";
const char* lbl_804CA618 = "SID_ROAR";
const char* lbl_804CA61C = "SID_SMASH";
const char* lbl_804CA620 = "SID_GRANDEUR";
const char* lbl_804CA624 = "SID_SOARING";
const char* lbl_804CA628 = "SID_DISPLEASURE";
/* the other skills */
const char* lbl_804CA62C = "SID_HEALINGHAND";
const char* lbl_804CA630 = "SID_EVILEYE";
const char* lbl_804CA634 = "SID_INSIGHT";
const char* lbl_804CA638 = "SID_VIGILANCE";
const char* lbl_804CA63C = "SID_MANTLE";
const char* lbl_804CA640 = "SID_HOWL";
const char* lbl_804CA644 = "SID_SONIC";
const char* lbl_804CA648 = "SID_CALL";
const char* lbl_804CA64C = "SID_VORTEX";
const char* lbl_804CA650 = "SID_HALFBEAST";
const char* lbl_804CA654 = "SID_BLESSING";
const char* lbl_804CA658 = "SID_BOON";
const char* lbl_804CA65C = "SID_REDWAVE";
const char* lbl_804CA660 = "SID_WHITEWAVE";
const char* lbl_804CA664 = "SID_BLACKWAVE";
const char* lbl_804CA668 = "SID_SHADE";
const char* lbl_804CA66C = "SID_HIDE";
const char* lbl_804CA670 = "SID_CORROSION";
const char* lbl_804CA674 = "SID_RELEASE";
const char* lbl_804CA678 = "SID_CATCH";
const char* lbl_804CA67C = "SID_BATTLEWISE";
const char* lbl_804CA680 = "SID_MIRACLE";
const char* lbl_804CA684 = "SID_RESOLVE";
const char* lbl_804CA688 = "SID_WRATH";
const char* lbl_804CA68C = "SID_CANCEL";
const char* lbl_804CA690 = "SID_ADEPT";
const char* lbl_804CA694 = "SID_COUNTER";
const char* lbl_804CA698 = "SID_VANTAGE";
const char* lbl_804CA69C = "SID_WARMUP";
const char* lbl_804CA6A0 = "SID_MERCY";
const char* lbl_804CA6A4 = "SID_THROUGH";
const char* lbl_804CA6A8 = "SID_NIHIL";
const char* lbl_804CA6AC = "SID_LUCKY";
const char* lbl_804CA6B0 = "SID_EXPERT";
const char* lbl_804CA6B4 = "SID_PROVOKE";
const char* lbl_804CA6B8 = "SID_DAUNT";
const char* lbl_804CA6BC = "SID_PARAGON";
const char* lbl_804CA6C0 = "SID_RENEWAL";
const char* lbl_804CA6C4 = "SID_CURE";
const char* lbl_804CA6C8 = "SID_BLOSSOM";
const char* lbl_804CA6CC = "SID_TEMPEST";
const char* lbl_804CA6D0 = "SID_SERENITY";
const char* lbl_804CA6D4 = "SID_CELERITY";
const char* lbl_804CA6D8 = "SID_SAVIOR";
const char* lbl_804CA6DC = "SID_GUARD";
const char* lbl_804CA6E0 = "SID_PAVIS";
const char* lbl_804CA6E4 = "SID_BEASTBUSTER";
const char* lbl_804CA6E8 = "SID_BIRDBUSTER";
const char* lbl_804CA6EC = "SID_DRAGONBUSTER";
const char* lbl_804CA6F0 = "SID_PARITY";
const char* lbl_804CA6F4 = "SID_GAMBLE";
const char* lbl_804CA6F8 = "SID_SMITE";
#pragma pop
#endif

/* Shown when a skill has no text: "The skill's name is not registered", "The help message is not registered". */
#define NO_SKILL_NAME                                                                                        \
    "\x83\x58\x83\x4C\x83\x8B\x96\xBC\x82\xAA\x93\x6F\x98\x5E\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB9" \
    "\x82\xF1"
#define NO_SKILL_HELP                                                                                        \
    "\x83\x77\x83\x8B\x83\x76\x83\x81\x83\x62\x83\x5A\x81\x5B\x83\x57\x82\xAA\x93\x6F\x98\x5E\x82\xB3\x82\xEA" \
    "\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1"

/* Skill record: message ids of the name and of two help texts, article for the name (-1: by its first letter). */
struct Item {
    void* unk0;
    void* unk4;
    void* unk8;
    void* unkC;
    u8 pad10[8];
    void* unk18;
    u8 pad1C;
    u8 unk1D;
};

static inline char* NameOf(Item* p) {
    char* def = (char*)NO_SKILL_NAME;
    if (p->unk4 == 0) {
        return def;
    }
    {
        char* s = fn_800D0864(p->unk4);
        if (s) {
            return s;
        }
        return def;
    }
}

char* fn_8011A054(const Item* p) {
    char* def = (char*)NO_SKILL_NAME;
    if (p->unk4 == 0) {
        return def;
    }
    {
        char* s = fn_800D0864(p->unk4);
        if (s) {
            return s;
        }
        return def;
    }
}

char* fn_8011A0A8(const Item* p) {
    char* def = (char*)NO_SKILL_HELP;
    if (p->unk8 == 0) {
        return def;
    }
    {
        char* s = fn_800D0864(p->unk8);
        if (s) {
            return s;
        }
        return def;
    }
}

char* fn_8011A100(const Item* p) {
    char* def = (char*)NO_SKILL_HELP;
    if (p->unkC == 0) {
        return def;
    }
    {
        char* s = fn_800D0864(p->unkC);
        if (s) {
            return s;
        }
        return def;
    }
}

void* fn_8011A158(Item* p) {
    if (p->unk18 == 0) {
        return 0;
    }
    return fn_8010B228(p->unk18);
}

static inline int ItemIdx(Item* q) {
    int idx = (s8)q->unk1D;
    char* s;
    if (idx != -1) {
        return idx;
    }
    s = NameOf(q);
    if (s == 0) {
        return 0;
    }
    switch (*s) {
    case 'A':
    case 'E':
    case 'I':
    case 'O':
    case 'U':
    case 'a':
    case 'e':
    case 'i':
    case 'o':
    case 'u':
        return 2;
    }
    return 1;
}

static inline char* ItemArticle(Item* q, void* x) {
    switch (fn_8024BC94()[0x1bc8]) {
    case 1:
        return fn_8010B384(ItemIdx(q), x);
    }
    return (char*)"";
}

/* The article of a skill's name; only one language (1) has them. */
char* fn_8011A174(Item** p, void* x) {
    if (*p == 0) {
        return (char*)"";
    }
    if ((int)fn_8024BC94()[0x1bc8] != 1) {
        return (char*)"";
    }
    return ItemArticle(*p, x);
}

struct ItemRef {
    void* item;
    u8 v4;
    u8 v5;
};

void fn_8011A298(ItemRef* d, Reader* r) {
    u8* g = fn_8024BCA0();
    u32 id = (u16)fn_8008A1B4(r);
    if (id == 0xffff) {
        r->cur += 2;
        d->item = 0;
    } else {
        int v;
        if (lbl_804CBFC8) {
            d->item = fn_8010B23C(fn_802447A0(lbl_804CBFC8, id));
        } else {
            d->item = fn_8010B22C(id);
        }
        d->v4 = fn_8008A1A0(r);
        d->v5 = v = fn_8008A1A0(r);
        if (*(u32*)(g + 0xc) < 0xd && d->v4 == 1) {
            d->v5 = (u8)v & ~2;
        }
    }
}

}
