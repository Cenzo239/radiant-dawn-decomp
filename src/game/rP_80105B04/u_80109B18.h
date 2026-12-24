#ifndef RP_U_80109B18_H
#define RP_U_80109B18_H

/* The string pool and the variables of the game data file (0x80109B18-0x8010B46C), defined once for all its per-function
   files. fn_80109B18 opens the data packages and looks the tables up by name; the small functions after the loaders give
   access to their records. C and C++ files share this header, so it only uses the basic types: include it after the types
   header. It defines data: only files whose functions are all in that link unit may include it. */

/* The strings of the file, which the compiler pools into one object (lbl_80367F68). */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Not game code (dead-stripped at link time): the strings in their original order, so that each one has its original offset
   in every file that includes this header. */
#pragma push
#pragma force_active off
#ifdef __cplusplus
extern "C"
#endif
void fe10_pool_order_80109B18(const char** p) {
    /* fn_80109B18: names of tables */
    *p++ = "DatabaseHead";
    *p++ = "SkillData";
    *p++ = "RelianceData";
    *p++ = "DivineData";
    *p++ = "TerrainData";
    *p++ = "FE10AnimHeader";
    *p++ = "FE10AnimMotion";
    *p++ = "FE10AnimWeapon";
    *p++ = "EffectData";
    *p++ = "ChapterData";
    *p++ = "GroupData";
    *p++ = "KiznaData";
    *p++ = "PersonData";  /* fn_80109DF8 */
    *p++ = "JobData";     /* fn_8010A2FC */
    *p++ = "ItemData";    /* fn_8010A958 */
    *p++ = "NOBTL_TABLE"; /* fn_8010AF44 */
    *p++ = "SFXC_";       /* fn_8010B260: prefix of the traits an item is effective against */
    /* fn_8010B384: the articles in front of an item name */
    *p++ = "";
    *p++ = "A ";
    *p++ = "An ";
    *p++ = "The ";
    *p++ = "a ";
    *p++ = "an ";
    *p++ = "the ";
}
#pragma pop
#endif

/* The records, with the fields this file reads; the code that uses a record has its own view of it. */
#if TARGET_PC
typedef u32 DataName; /* host: the records hold 32-bit pointers */
#else
typedef const char* DataName;
#endif

/* The first three are built by their loaders, one after the other from the entries of the table. */
typedef struct PersonData {
    DataName pid;          /* 0x00: "PID_..." */
    u8 pad4[0x1C - 0x04];
    u16 no;                /* 0x1C: its number, from 1 */
    u8 pad1E[0xFC - 0x1E];
} PersonData;
typedef struct JobData {
    DataName jid;          /* 0x00: "JID_..." */
    u8 pad4[0xEC - 0x04];
    u16 no;                /* 0xEC: its number, from 1 */
    u8 padEE[0x11C - 0xEE];
} JobData;
typedef struct ItemData {
    DataName iid;          /* 0x00: "IID_..." */
    u8 pad4[0x0E - 0x04];
    u16 no;                /* 0x0E: its number, from 1 */
    u8 pad10[0x50 - 0x10];
} ItemData;
/* The rest are used where the package has them. */
typedef struct SkillData {
    u8 pad0[0x2C];
} SkillData;
typedef struct TerrainData {
    DataName name;         /* 0x00: fn_8011D17C makes the hash values of the names from it */
    u8 pad4[0x10 - 0x04];
} TerrainData;
typedef struct RelianceData { /* the supports of a character: fn_801198C8 walks the records, whose size depends on count */
    DataName pid;          /* 0x00 */
    s32 count;             /* 0x04: partners, 8 bytes each, from 0x08 on */
} RelianceData;
typedef struct AnimData {
    DataName name;         /* 0x00 */
    u8 pad4[0x14 - 0x04];
} AnimData;
typedef struct EffectData {
    u8 pad0[4];
    DataName name;         /* 0x04 */
    u8 pad8[0x18 - 0x08];
} EffectData;
typedef struct ChapterData {
    DataName name;         /* 0x00 */
    u8 pad4[0x84 - 0x04];
    u8 id;                 /* 0x84: the number the game state keeps */
    u8 pad85[0xB4 - 0x85];
} ChapterData;
typedef struct DivineData { /* an affinity */
    u8 pad0[4];
    u8 bonus[6];           /* 0x04: fn_8012EC2C adds each of them n times */
    u8 padA[2];
} DivineData;
typedef struct GroupData {
    u8 pad0[8];
    DataName mid;          /* 0x08: message id of its name (fn_8010E9A4) */
} GroupData;
typedef struct KiznaData { /* a pair of characters with a bond; the list ends with a = 0 */
    DataName a;            /* 0x00: fn_80112C84 replaces both names by the persons */
    DataName b;            /* 0x04 */
    u8 active;             /* 0x08 */
    s8 bonus;              /* 0x09 */
} KiznaData;

#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern void* lbl_804CB780;
extern void* lbl_804CB784;
extern void* lbl_804CB788;
extern void* lbl_804CB78C;
extern int lbl_804CB790;
extern PersonData* lbl_804CB794;
extern int lbl_804CB798;
extern JobData* lbl_804CB79C;
extern int lbl_804CB7A0;
extern ItemData* lbl_804CB7A4;
extern int lbl_804CB7A8;
extern SkillData* lbl_804CB7AC;
extern TerrainData* lbl_804CB7B0;
extern RelianceData* lbl_804CB7B4;
extern int lbl_804CB7B8;
extern AnimData* lbl_804CB7BC;
extern void* lbl_804CB7C0;
extern void* lbl_804CB7C4;
extern int lbl_804CB7C8;
extern EffectData* lbl_804CB7CC;
extern int lbl_804CB7D0;
extern ChapterData* lbl_804CB7D4;
extern DivineData* lbl_804CB7D8;
extern int lbl_804CB7DC;
extern GroupData* lbl_804CB7E0;
extern KiznaData* lbl_804CB7E4;
#else
/* The open packages (fn_800CDCEC gives their names). */
void* lbl_804CB780;         /* FE10Data.cms */
void* lbl_804CB784;         /* FE10Anim.cms */
void* lbl_804CB788;         /* FE10Effect.cms */
void* lbl_804CB78C;         /* FE10Growth.cms */
/* The tables; an int in front of one is the number of its records. */
int lbl_804CB790;
PersonData* lbl_804CB794;
int lbl_804CB798;
JobData* lbl_804CB79C;
int lbl_804CB7A0;
ItemData* lbl_804CB7A4;
int lbl_804CB7A8;
SkillData* lbl_804CB7AC;
TerrainData* lbl_804CB7B0;
RelianceData* lbl_804CB7B4;
int lbl_804CB7B8;
AnimData* lbl_804CB7BC;
void* lbl_804CB7C0;         /* FE10AnimMotion: a u16 count, a u16, then the entries (fn_800F0994) */
void* lbl_804CB7C4;         /* FE10AnimWeapon: the same (fn_800F080C) */
int lbl_804CB7C8;
EffectData* lbl_804CB7CC;
int lbl_804CB7D0;
ChapterData* lbl_804CB7D4;
DivineData* lbl_804CB7D8;
int lbl_804CB7DC;
GroupData* lbl_804CB7E0;
KiznaData* lbl_804CB7E4;
#endif
#ifdef __cplusplus
}
#endif

#endif
