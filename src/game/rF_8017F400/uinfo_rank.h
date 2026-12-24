/* Rank letters of the bond level ("-", C, B, A): table lbl_8036E050, strings lbl_804CF380..lbl_804CF38C, not in
   the string pool. The original TU has them in front of everything else, so the inline comes from a header. */
#ifndef RF_UINFO_RANK_H
#define RF_UINFO_RANK_H
#include "game/rF_8017F400/types.h"
#pragma push
#pragma pool_strings off
#pragma readonly_strings on
static inline const char* RankStr(u8 k) {
    const char* tbl[4] = {"\x81\x7C", "\x82\x62", "\x82\x61", "\x82\x60"};
    return tbl[k];
}
#pragma pop
#endif
