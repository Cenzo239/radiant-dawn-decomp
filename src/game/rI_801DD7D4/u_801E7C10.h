/* What the files of 0x801E75B0..0x801E9868 (the scrolling lists of units) share; only that unit includes it.

   Rank letters of the bond level ("-", C, B, A) for fn_801E8A84: table lbl_8036EED0 and its four
   strings lbl_804CF920..lbl_804CF92C, which are .sdata2 objects and not part of the string pool (lbl_8036EEE0).
   The TU has them ahead of everything else (fn_801E7C10's literals start at lbl_804CF930): MWCC makes the table
   where the inline is defined, so the original inline came from a header. Same table as RankStr of
   game/rF_8017F400/uinfo_rank.h; this one hands the string back through a reference, which fn_801E8A84 needs
   (returned by value, it lands in another saved register). */
#ifndef U_801E7C10_H
#define U_801E7C10_H
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
static inline void RankStr(unsigned char k, const char*& s) {
    /* Shift-JIS full-width "-", "C", "B", "A" */
    const char* tbl[4] = {"\x81\x7C", "\x82\x62", "\x82\x61", "\x82\x60"};
    s = tbl[k];
}
#pragma pop

/* The strings of the functions, which the compiler pools into one read-only object, lbl_8036EEE0 (0x26 bytes). */
#pragma pool_strings on
#pragma readonly_strings on
#if !TARGET_PC
/* Scaffolding, not game code (dead-stripped at link time): the strings in their original order, so that each one has its
   original offset in every file that includes this header. No function of the unit uses the first one. */
#pragma push
#pragma force_active off
extern "C" void fe10_pool_order_801E7C10(const char** p) {
    *p++ = "\x91\xD2\x8B\x40";            /* 0x00: Shift-JIS "waiting", the motion fn_801EA538 sets too */
    *p++ = "#E%s";                        /* 0x05: a name or a rank (fn_801E7C10, fn_801E8A84) */
    *p++ = "SFX_SYS_CURSOR_WINDOW_MOVE1"; /* 0x0A: the cursor moved (fn_801E8680) */
}
#pragma pop
#endif
#endif
