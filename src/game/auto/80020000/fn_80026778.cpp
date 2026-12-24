/* fn_80026778: static initialiser (__sinit) of the settings of a staged battle ("Netuzo"). Exact. */
extern "C" {
/* What happens in a staged battle. The script commands Netuzo* fill it (the names of the members come from theirs, see
   rD_8008E3B4/commands.txt), the battle code reads it and fn_8006CE30 clears it. */
struct Netuzo {
    unsigned char result[32];     /* 0x00 of strike i (NetuzoSet): 1 hits, 2 critical, 4 misses, 8 no more strikes */
    short skills[32];             /* 0x20 flags of the skills it triggers */
    short damage[32];             /* 0x60 NetuzoSetD; 12345: not set */
    unsigned char cur;            /* 0xA0 index of the strike the battle is at */
    unsigned char set;            /* 0xA1 there are strikes */
    unsigned char disableFlatter; /* 0xA2 no second attack of the faster unit */
    unsigned char skill;          /* 0xA3 NetuzoSkill: result of the rolls for skills */
    unsigned char disableBGM;     /* 0xA4 */
    signed char weather;          /* 0xA5 -1: not set */
    char bg[32];                  /* 0xA6 name of the background, "": not set */
    void* weapon[2];              /* 0xC8 of the two units */
};
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Netuzo lbl_803C8DA0;
#else
Netuzo lbl_803C8DA0;
#endif

/* NetuzoInit (fn_800977CC) does the same */
static inline void init(Netuzo* s) {
    s->set = 0;
    s->disableFlatter = 0;
    s->skill = 0;
    s->disableBGM = 0;
    s->cur = 0;
    for (int i = 0; i < 32; i++) {
        s->result[i] = 0;
        s->skills[i] = 0;
        s->damage[i] = 12345;
    }
}

void fn_80026778() {
    init(&lbl_803C8DA0);
    lbl_803C8DA0.weather = -1;
    lbl_803C8DA0.bg[0] = 0;
    lbl_803C8DA0.weapon[0] = 0;
    lbl_803C8DA0.weapon[1] = 0;
}
}
