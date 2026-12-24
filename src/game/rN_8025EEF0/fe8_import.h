/* The import of a Path of Radiance save (0x8026C1C8..0x8026D458; the code calls that game "FE8"). */
#ifndef RN_8025EEF0_FE8_IMPORT_H
#define RN_8025EEF0_FE8_IMPORT_H

/* A character: its id in Path of Radiance and, where it differs, its id in this game (0 otherwise). Both without the
 * "PID_" in front. The index is the character number the import works with. */
struct NamePair { const char* a; const char* b; };
#define FE8_CHARACTERS 0x47

extern "C" {
extern NamePair lbl_803922E8[FE8_CHARACTERS]; /* defined in fn_8026C1C8.cpp */
}

#if !TARGET_PC
/* The string pool of these functions, lbl_8037336C, in the original order. Fe8StringPool is scaffolding: it gives each
 * string its pool offset in every file that includes this header and is not game code (dead-stripped at link time).
 * No function left in the game uses the strings from 0x78 on: they belong to one that the linker removed. */
#pragma push
#pragma pool_strings on
#pragma readonly_strings on
extern "C" void Fe8StringPool(const char** p) {
    p[0] = "J8DB";            /* 0x00 job data */
    p[1] = "P8DB";            /* 0x05 person data */
    p[2] = "PersonData8";     /* 0x0A */
    p[3] = "JobData8";        /* 0x16 */
    p[4] = "SI8_HIGHER";      /* 0x1F skill of the promoted classes */
    p[5] = "RelianceData8";   /* 0x2A support partners */
    p[6] = "IID_COIN";        /* 0x38 */
    p[7] = "FLG_8_%s_%s_C";   /* 0x41 support level flags */
    p[8] = "FLG_8_%s_%s_B";   /* 0x4F */
    p[9] = "FLG_8_%s_%s_A";   /* 0x5D */
    p[10] = "LARGO";          /* 0x6B */
    p[11] = "PID_%s";         /* 0x71 */
    p[12] = "";               /* 0x78 */
    p[13] = "FE8.mci";        /* 0x79 */
    p[14] = "FE8Data.bin";    /* 0x81 */
}
#pragma pop
#endif

#endif
