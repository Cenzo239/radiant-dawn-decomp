#ifndef RP_U_8010B46C_H
#define RP_U_8010B46C_H

/* The string pool of the deployment file (0x8010B46C-0x8010E9AC) and the variable that several of its per-function files
   use. The rest of its data is where its only user is: the buffers in fn_8010B528.cpp and fn_8010DB48.cpp, the script in
   fn_8010B964.cpp. C and C++ files share this header, so it only uses the basic types: include it after the types
   header. It defines data: only files whose functions are all in that link unit may include it. */

/* The strings of the functions, which the compiler pools into one object (lbl_80368054). */
#pragma pool_strings on
#pragma readonly_strings on

#if !TARGET_PC
/* Not game code (dead-stripped at link time): the strings in their original order, so that each one has its original offset
   in every file that includes this header. Six of them have no user: they belong to functions the linker removed. */
#pragma push
#pragma force_active off
#ifdef __cplusplus
extern "C"
#endif
void fe10_pool_order_8010B46C(const char** p) {
    /* removed: five Japanese names */
    *p++ = "\x92\xca\x8f\xed";     /* normal */
    *p++ = "\x8b\xad\x90\xa7";     /* forced */
    *p++ = "\x97" "D\x90\xe6";     /* priority */
    *p++ = "\x95\xa1\x90\xbb";     /* copy */
    *p++ = "\x82\xc8\x82\xb5";     /* none */
    *p++ = "SEQ_SAFETYMOVE";       /* fn_8010BCBC */
    *p++ = "_mikata_";             /* fn_8010BED8 */
    *p++ = "";                     /* fn_8010D3BC, fn_8010D8B4 */
    *p++ = "_first";               /* removed */
    *p++ = "_engn";                /* fn_8010DAC4 */
    /* fn_8010DB48, fn_8010DC58, fn_8010DD58: the files of a map's deployments */
    *p++ = "zmap/";
    *p++ = "/dispos.cmp";
    *p++ = "/dispos_c.bin";
    *p++ = "/dispos_n.bin";
    *p++ = "/dispos_h.bin";
    /* fn_8010DE10: ends of the names of the tables in them */
    *p++ = "_n";
    *p++ = "_h";
    *p++ = "_c";
}
#pragma pop
#endif

/* The units that the last deployment brought. fn_800D97C0, fn_800D9800 and fn_800D9834 read it through fn_8010B46C. */
typedef struct Roster {
    u8 lock;       /* 0x00: 0 while the deployment runs, 1 when it has ended */
    u8 pad1;
    u16 n;         /* 0x02: units in ids */
    u16 ids[0x80]; /* 0x04 */
} Roster;

#ifdef __cplusplus
extern "C" {
#endif
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern Roster lbl_803EC1D0;
#else
Roster lbl_803EC1D0;
#endif
#ifdef __cplusplus
}
#endif

#endif
