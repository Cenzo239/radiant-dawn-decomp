#ifndef AUTO_U_800607A0_H
#define AUTO_U_800607A0_H
/* What the files of 0x800607A0..0x80063DFC share: the methods of the global game data (one original file).
 * Include it after the header with the integer types (m2c_prelude.h in the C files, base.h or decls.h of
 * game/rC2_8005259C in the C++ files). */

/* Bit set with virtual save and load: BitSet<N> of game/rS_8023FD30/savejob.h. Its class table has two zero words (no
 * type information) and the two functions; each writes or reads N / 8 raw bytes. */
struct BitSetVt {
    void* rtti;
    int offset;
    void (*save)(void* set, void* stream);
    void (*load)(void* set, void* stream);
};
struct BitSet128 {
    const struct BitSetVt* vt;
    u32 w[128 / 32];
};
struct BitSet384 {
    const struct BitSetVt* vt;
    u32 w[384 / 32];
};

#ifdef __cplusplus
extern "C" void* memset(void*, int, u32);
/* std::fill_n for bytes: the value comes by reference */
static inline void FillBytes(u8* p, u32 n, const int& value) {
    memset(p, (u8)value, n);
}
/* Clears a table with one flag per unit class (UnitSub+8, 0 to 10). It is one inline for fn_8006132C and fn_80062914:
 * its 0 is an object in .sdata (lbl_804CA378), and the two share it. */
static inline void ClearClassMask(u8* mask) {
    FillBytes(mask, 11, 0);
}

#if !TARGET_PC
/* The strings of the functions are one read-only object (lbl_803620E4, 0x74 bytes). They are written as literals, so
 * that the pool belongs to the source like in the original. */
#pragma pool_strings on
#pragma readonly_strings on
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has
 * its original offset in every file that includes this header. */
extern "C" void GameDataStrPool(const char** p) {
    *p++ = "C01";                    /* 0x00: names of chapters, compared by fn_800607A0 (C02) and fn_800607E4 (C04); */
    *p++ = "C02";                    /* the three other tests are not in the DOL, nothing calls them */
    *p++ = "C03";
    *p++ = "C04";
    *p++ = "C0407e";                 /* 0x10 */
    *p++ = "TUT_DATA";               /* 0x17: table of the tutorials, by difficulty */
    *p++ = "gf_gameover";            /* 0x20: event flags */
    *p++ = "gf_complete";            /* 0x2C */
    *p++ = "Startup";                /* 0x38: event scripts */
    *p++ = "RegistLocationTT";       /* 0x40 */
    *p++ = "debug_%s_c";             /* 0x51: name of the debug unit placement of a chapter */
    *p++ = "zmap/debug/dispos_c.bin"; /* 0x5C: the file with the debug placements */
}
#endif
#else
#if !TARGET_PC
/* Functions and data the C files share with the C++ files, declared with the types game/rC2_8005259C/decls.h gives
 * them (that header needs C++; it has the fields of the game data). */
struct GameData {
    u8 x[0x988];
};
struct NamedThing;
extern struct GameData lbl_803CAB38;
void fn_80062380(struct GameData* g, void* p);
struct NamedThing* fn_8010B094(u8 id);
u8 fn_80092E10(struct NamedThing* t);
void fn_80114D00(void* p);
int fn_8013B9A8(void);
char* strcpy(char* d, const char* s);
#endif
#endif
#endif
