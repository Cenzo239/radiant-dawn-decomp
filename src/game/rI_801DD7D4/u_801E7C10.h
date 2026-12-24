/* Rank letters of the bond level ("-", C, B, A) for unit 801E7C10-801E97E4: table lbl_8036EED0 and its four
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
#endif
