#ifndef RT_U_80026898_H
#define RT_U_80026898_H

/* The battle context (lbl_803C8E80, constructed by fn_8002DDD4) and the records it is made of. Many files use it, each
   with its own view (Battle in rB_8002E1C4/battle.h, BattleState in rB_8002E1C4/types.h, ...); the names here come from
   those files and from the functions the comments give. C and C++ files share this header, so it only uses the basic
   types: include it after them. */

/* The record with which __register_global_object chains the destructor of a global object. */
typedef struct DtorRecord {
    struct DtorRecord* next;
    void* dtor;
    void* obj;
} DtorRecord;

/* A skill in the list of a unit, a person or a class (fn_8011B77C looks one up) */
typedef struct SkillSlot {
    const u8* skill;            /* 0x00: its record, 0 = empty */
    u8 kind;                    /* 0x04: 0 from the person, 1 from the class, 2 added later */
    u8 flags;                   /* 0x05: 1 byte 0x20 of the record is 0; 2 takes no room (fn_8011B32C) */
    u8 pad6[2];
} SkillSlot;

/* An item in the inventory or in the hands of a unit; fn_80111B34 constructs it, fn_80111C24 destroys it */
typedef struct ItemSlot {
    const void* item;           /* 0x00: the item record, 0 = no item */
    u8 uses;                    /* 0x04: uses left */
    u8 flags;                   /* 0x05: 0x80 equipped, 0x20 forged (name, bonuses and colour are its own), 0x10 never
                                         runs out */
    char name[0x18];            /* 0x06 */
    s8 mt, hit, crt, wt;        /* 0x1E */
    u8 r, g, b, a;              /* 0x22 */
    u8 x26;
} ItemSlot;

/* 96 flags that a save keeps. A unit has four of them, with one flag per partner of its supports (fn_8012E3AC,
   fn_8012E440). */
typedef struct FlagSetVt {
    void* rtti;
    int offset;
    void (*save)(void);         /* 0x08: (set, stream) writes the flags */
    void (*load)(void);         /* 0x0C: reads them */
} FlagSetVt;
typedef struct FlagSet {
    FlagSetVt* vt;              /* lbl_80379438 */
    u32 bits[3];
} FlagSet;

/* A character (fn_80109DF8 loads the table; fn_80118D24 constructs one) */
typedef struct PersonData {
    const char* pid;            /* 0x00: "PID_..." */
    const char* name;           /* 0x04: message ids: name, reading of the name, description */
    const char* reading;        /* 0x08 */
    const char* help;           /* 0x0C */
    const char* face;           /* 0x10: "FID_..." */
    const char* jid;            /* 0x14: the class it starts with */
    u32 x18;
    u16 no;                     /* 0x1C: its number, from 1 */
    u8 level;                   /* 0x1E: the level it starts with */
    s8 build;                   /* 0x1F */
    u8 x20;
    s8 authority;               /* 0x21: 5 hit and avoid each for the units it leads (fn_8002F220) */
    s8 base[8];                 /* 0x22: HP, strength, magic, skill, speed, luck, defence, resistance */
    s8 growth[8];               /* 0x2A */
    s16 weaponExp[12];          /* 0x32: one per kind of weapon */
    SkillSlot skills[18];       /* 0x4C */
    void* support;              /* 0xDC: its possible partners */
    u8 xE0;                     /* 0xE0: bits compared with a byte of the chapter when it falls (fn_8011E414) */
    s8 affinity;                /* 0xE1 */
    u8 gauge;                   /* 0xE2: transformation gauge at the start */
    s8 bioStep;                 /* 0xE3: biorhythm, as in UnitState; -1 = random */
    s8 bioCurve;                /* 0xE4 */
    s8 bioPhase;                /* 0xE5 */
    u8 padE6[2];
    s8 gaugeStep[4];            /* 0xE8: how the gauge changes (fn_8012857C) */
    u32 xEC[4];
} PersonData;

/* A class (fn_8010A2FC loads the table; fn_80118DF4 constructs one) */
typedef struct JobData {
    const char* jid;            /* 0x00: "JID_..." */
    const char* name;           /* 0x04: message ids, as in PersonData */
    const char* reading;        /* 0x08 */
    const char* help;           /* 0x0C */
    struct JobData* x10;
    struct JobData* next;       /* 0x14: the class it changes to */
    struct JobData* form;       /* 0x18: the other form of a laguz */
    const char* iid;            /* 0x1C: the weapon of a laguz (fn_80128AA0) */
    const char* x20;
    SkillSlot skills[18];       /* 0x24 */
    u32 xB4;
    s16 weaponMin[12];          /* 0xB8: weapon exp it starts with, one per kind; 0 = cannot use the kind */
    s16 weaponMax[12];          /* 0xD0 */
    const char* weaponRanks;    /* 0xE8: weaponMin as text */
    u16 no;                     /* 0xEC: its number, from 1 */
    u16 traits;                 /* 0xEE: what makes a weapon effective against it: bit i is trait i of fn_801109FC */
    u8 build;                   /* 0xF0 */
    struct {
        u8 kind;
        s8 weight;
    } mount[2];                 /* 0xF1 */
    u8 move;                    /* 0xF5 */
    u8 xF6;
    u8 capacity;                /* 0xF7: room for skills (fn_80127A90) */
    u8 xF8;
    u8 terrain;                 /* 0xF9: its column in the movement costs of a terrain */
    u8 changeLevel;             /* 0xFA: the level at which experience changes the class, 0 = none (fn_8006D19C) */
    u8 maxLevel;                /* 0xFB: 40 for a laguz, 20 for the others */
    s8 base[8];                 /* 0xFC: in the order of the person's */
    s8 max[8];                  /* 0x104 */
    s8 growth[8];               /* 0x10C */
    s8 gain[8];                 /* 0x114: what a change to it adds */
} JobData;

/* The units of one side; lbl_804CB814 points to the table of the eleven sides */
typedef struct Force {
    struct UnitState* head;
    struct UnitState* tail;
    u8 no;                      /* 0x08: 0 is the player's */
} Force;

/* What the game keeps of a unit: the table lbl_804CB810 has 254 of them, and each side of a battle starts with a copy */
typedef struct UnitState {
    /* 0x000: its model on the map (MapUnit in rE_800E5DE4/mapunit.h). A battle does not use its copy. */
    u16 spriteFlags;
    u8 sprite[0xE4 - 0x02];
    struct UnitState* prev;     /* 0x0E4: in the list of its side */
    struct UnitState* next;     /* 0x0E8 */
    PersonData* person;         /* 0x0EC */
    JobData* job;               /* 0x0F0 */
    Force* force;               /* 0x0F4 */
    struct UnitState* partner;  /* 0x0F8: the unit it carries, or the one that carries it */
    u8 id;                      /* 0x0FC: its number in the table, from 1 */
    u8 belong;                  /* 0x0FD: script command UnitSetBelong */
    s8 level;                   /* 0x0FE */
    u8 exp;                     /* 0x0FF */
    u8 gauge;                   /* 0x100: transformation gauge of a laguz, 0-30 */
    u8 x101;
    s8 x, y;                    /* 0x102: its tile */
    unsigned long long flags;   /* 0x108: script command UnitSetStatus */
    u16 status[2];              /* 0x110: bad status, bit fields with the turns left (rP_80105B04/fn_8010889C.cpp) */
    s8 hp;                      /* 0x114 */
    s8 buildBonus;              /* 0x115 */
    s8 moveBonus;               /* 0x116 */
    u8 team;                    /* 0x117: script command UnitSetTeam */
    s8 affinity;                /* 0x118: -1 = the person's */
    s8 stat[8];                 /* 0x119: added to the bases of the person and the class, in their order */
    s8 x121[8];
    SkillSlot skills[18];       /* 0x12C */
    ItemSlot items[7];          /* 0x1BC */
    s16 weaponExp[12];          /* 0x2D4 */
    FlagSet talked;             /* 0x2EC: the partners it has talked to in the base */
    PersonData* bond;           /* 0x2FC: the partner it has a bond with */
    u8 support[0x48];           /* 0x300: points with each partner */
    FlagSet talkA;              /* 0x348: the talks in battle at each level of a support */
    FlagSet talkB;              /* 0x358 */
    FlagSet talkC;              /* 0x368 */
    s8 bioCurve;                /* 0x378: biorhythm (fn_801070A4); -1 in the next three = the person's */
    s8 bioStep;                 /* 0x379: what a turn adds to bioTime (fn_80042D38) */
    s16 bioPhase;               /* 0x37A */
    s16 bioTime;                /* 0x37C */
    u16 x37E;
    s8 origin;                  /* 0x380: script command UnitSetOrigin, -1 = not set */
    /* 0x382: what it has done */
    u16 battles;
    u16 kills;                  /* 0x384 */
    u16 chapterKills;           /* 0x386: in this chapter */
    u16 steps;                  /* 0x388: tiles it has walked */
    u16 x38A;
    u16 x38C;
    u8 chapter;                 /* 0x38E: the chapter of its last kill, or the one it fell in */
    u8 chapters;                /* 0x38F: number of chapters it was in */
    /* 0x390: how the computer moves it; the script commands UnitSetCp* set the lists and the flags */
    u8 cp[4];
    const char* attackSeq;      /* 0x394 */
    const char* moveSeq;        /* 0x398 */
    const char* twiceMoveSeq;   /* 0x39C */
    const char* healSeq;        /* 0x3A0 */
    const char* moveType;       /* 0x3A4 */
    u8 x3A8;
    void* x3AC;
    u8 seqPos[4];               /* 0x3B0: the command each list is at */
    u32 cpFlags;                /* 0x3B4 */
    u16 x3B8;
    s8 x3BA;
    s8 x3BB;
    u8 x3BC;
    s16 score;                  /* 0x3BE: of the action it has chosen */
    struct UnitState* leader;   /* 0x3C0 */
    struct {                    /* 0x3C4: its last action (fn_80129150 constructs it, fn_80129170 fills it) */
        struct UnitState* target;
        u8 action;
        u8 item;
        s8 x0, y0, x1, y1, x2, y2;
    } last;
    u8 path[0x20];              /* 0x3D0: directions 1, 2, 4 and 8; 0x40 ends it */
} UnitState;

/* One side of a battle: the copy of the unit, its weapon and what the battle works out for it. fn_8002E3D4 clears it,
   fn_8002E508 copies it and fn_8002E7E0 takes the results back to the unit. */
typedef struct BattleUnit {
    UnitState u;                /* 0x000 */
    UnitState* unit;            /* 0x3F0: the unit itself, 0 = an object of the map */
    ItemSlot weapon;            /* 0x3F4: emptied when it cannot use the weapon in this battle */
    ItemSlot equipped;          /* 0x41C: the same weapon, whether it can use it or not */
    s8 slot;                    /* 0x444: place of the weapon in the inventory, -1 = none */
    u8 result;                  /* 0x445: of its last strike: 0x6E hit, 0x6F critical, 0x70 missed (fn_8002FF14) */
    u8 effective;               /* 0x446: its weapon is effective against the opponent */
    /* 0x448: fn_8002F220 works these out */
    s16 attack;
    s16 defence;                /* 0x44A: resistance against magic */
    s16 speed;                  /* 0x44C: 4 more than the opponent's are a second attack */
    s16 hit;                    /* 0x44E */
    s16 avoid;                  /* 0x450 */
    s16 hitRate;                /* 0x452: hit less the avoid of the opponent */
    s16 critical;               /* 0x454 */
    s16 dodge;                  /* 0x456 */
    s16 criticalRate;           /* 0x458 */
    s16 damage;                 /* 0x45A: of the strike */
    s16 drain;                  /* 0x45C: HP it gets back from the strike */
    u16 effects;                /* 0x45E: the traits it is effective against */
    const void* terrain;        /* 0x460: the terrain of its tile and the bonuses of it (fn_8002F14C) */
    u8 terrainDefence;          /* 0x464 */
    u8 terrainResistance;       /* 0x465 */
    u8 terrainAvoid;            /* 0x466 */
    s16 logged[6];              /* 0x468: as the log has them: full HP, HP, attack, defence, hitRate, criticalRate */
    s16 triangleAttack;         /* 0x474: bonuses of the weapon triangle (fn_8002A8A4) */
    s16 triangleHit;            /* 0x476 */
    s16 distanceHit;            /* 0x478: a bow loses 30 for each tile nearer or farther than 2 (fn_8002AFBC) */
    u8 rankUp;                  /* 0x47A: its rank with the weapon has risen */
    u8 broken;                  /* 0x47B: the weapon has run out of uses */
    s8 uses;                    /* 0x47C: uses left of the weapon */
    u8 disarmed;                /* 0x47D: the opponent's SID_RELEASE has disabled the weapon (fn_80030C78) */
    s8 height;                  /* 0x47E: 1 above the opponent, -1 below */
    u8 expGain;                 /* 0x47F */
    u8 triangle;                /* 0x480: a triangle attack: the next strike is critical */
    u8 protector;               /* 0x481: it took the place of the unit attacked (fn_8002DBA0): it does not strike back */
    u8 cancel;                  /* 0x482: its skill SID_CANCEL keeps the opponent from striking next */
    u8 unarmed;                 /* 0x483: a laguz that strikes back without its other form (fn_8002EB30) */
    u8 gaugeMoved;              /* 0x484 */
    s16 answer;                 /* 0x486: log code of the opponent's skill that answers the strikes, 0 = none */
    s16 answerDamage;           /* 0x488: what it has dealt, then what the skill gives back (fn_80027AE0) */
    u8 harmless;                /* 0x48A: the opponent has SID_WEAK_A and its weapon is none of those that work */
    u8 left;                    /* 0x48B: it stands on the left in the scene */
    u32 x48C;
    u8 x490[2];
    u8 hurtOpponent;            /* 0x492 */
    s8 statGain[8];             /* 0x493: of a level up */
    UnitState* supporter;       /* 0x49C: the partner whose support it has */
} BattleUnit;

/* What happens in the battle, step by step: the scene that shows it reads this (fn_80025FE0-fn_800265B4) */
typedef struct BattleEvent {
    u8 code;                    /* 0 ends the list */
    u8 x1;
    s16 value;
} BattleEvent;
typedef struct BattleLog {
    s16 count;                  /* 0x000: number of events, or the place of a reader */
    s16 groupStart;             /* 0x002: count where the open group starts */
    BattleEvent events[511];    /* 0x004 */
    BattleEvent* group;         /* 0x800: head of the open group; its value becomes the size of the group (fn_80026288) */
    u8 side;                    /* 0x804: who strikes, 0 the attacker: fn_8002607C gives each side codes of its own */
} BattleLog;

/* A battle: fn_800269E4 and the functions after it prepare it, fn_8002B2AC fights it.
   Some of the flags: 0x1 the attacker is alone, 0x2 fought, 0x4 an item is used, 0x10 the level is full and the class
   changes, 0x100 against an object of the map (its kind in 0x180000), 0x400 experience, 0x800 level up, 0x2000 made by
   fn_8006CE30 to show a class change, 0x4000 staged (lbl_803C8DA0), 0x10000 the gauge of a laguz moves, 0x40000 a
   protector stepped in, 0x1000000 the heights count, 0x80000000 on the map, without a scene. */
typedef struct BattleContext {
    BattleUnit units[3];        /* 0x0000: the attacker, the defender and the unit that a protector replaced */
    BattleLog log;              /* 0x0DE0 */
    int distance;               /* 0x15E8 */
    u32 flags;                  /* 0x15EC */
    UnitState* triangle[2];     /* 0x15F0: the partners of a triangle attack (fn_8002D430) */
    const void* terrain;        /* 0x15F8: the terrain that chooses the background */
    s8 weather;                 /* 0x15FC: -1 = not set */
    u8 x15FD;                   /* 0x15FD: fn_8013B664 of the map */
    const char* bgm;            /* 0x1600: the music, 0 = none (fn_800689D4) */
    char map[0x20];             /* 0x1604: name of the map */
    char background[0x20];      /* 0x1624: name of the background */
} BattleContext;

#endif
