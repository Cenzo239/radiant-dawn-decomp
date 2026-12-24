/* What the per-function files of 80121E3C..801282F0 (one original file) share: the test for Yune's protection, which the
 * eight functions that sum up a stat bonus have inline (fn_801243F4.cpp, fn_80124CF0.cpp, fn_801252F8.cpp).
 *
 * The test is a method because the original's is: the compiler makes each string of a class's inline method a writable
 * object of its own, behind everything else in .data and the last one first (lbl_80385DBC is the name for `get`,
 * lbl_80385DD0 the one for `has`), and all the functions that inline it share them. The strings of plain functions go into
 * the file's read-only pool. Names are guesses. */
#ifndef RH_80112B48_U_80121E3C_H
#define RH_80112B48_U_80121E3C_H
#include "game/rH_80112B48/unit.h"

extern "C" {
extern u32 fn_80076D18(const char*);              /* hash of a name */
extern int fn_80291188(const char*, const char*); /* strcmp */
}

/* The named flags of the game state. */
struct FlagTable {
    u8 pad0[0x144];
    const char* names[0x80]; /* 0x144 */
    u32 hashes[0x80];        /* 0x344 */
    u8 bits[0x10];           /* 0x544 */

    int find(const char* name) {
        u32 h = fn_80076D18(name);
        int i;
        for (i = 0; i < 0x80; i++) {
            if (h == hashes[i] && fn_80291188(names[i], name) == 0) {
                return i;
            }
        }
        return -1;
    }
    bool testBit(int i) {
        if (i < 0 || i >= 0x80) {
            return false;
        }
        return bits[i >> 3] & (1 << (i & 7));
    }
    bool getBit(int i) {
        if (i < 0 || i >= 0x80) {
            return false;
        }
        return testBit(i);
    }
    bool has(const char* name) {
        return find(name) >= 0;
    }
    bool get(const char* name) {
        return getBit(find(name));
    }
};
extern "C" {
extern FlagTable lbl_803CAB38;
}

/* Yune's protection: while the flag of that name is set, the units of the sides that isOn lets through get the bonuses of
 * the difficulty (fn_8010F030 and the seven getters behind it, one for each stat). */
struct YuneProtection {
    static BOOL isOn(Unit* u) {
        if (u == 0) {
            return 0;
        }
        switch (u->team[8]) {
        case 1:
        case 4:
        default:
            return 0;
        case 0:
        case 2:
        case 3:
        case 5:
            break;
        }
        /* "G_0407_" and the name of the protection in Shift-JIS */
        return lbl_803CAB38.has("G_0407_\x83\x86\x83\x93\x83\x6B\x82\xCC\x89\xC1\x8C\xEC") &&
               lbl_803CAB38.get("G_0407_\x83\x86\x83\x93\x83\x6B\x82\xCC\x89\xC1\x8C\xEC");
    }
};

#endif
