/* FE10 port: written for this repository. The types and the names __lconv and _current_locale are
   those of the public MSL headers (internal/locale.h, after the ogws, wii-ipl and Petari decomps);
   the component names are guesses. The values are the "C" locale. main.dol has no function of this
   file (nothing it links calls setlocale or localeconv). */
#include <internal/locale.h>
#include <limits.h>

/* the original keeps the strings below in read-only sections, one object per string */
#pragma readonly_strings on
#pragma pool_strings off

extern const unsigned short __ctype_mapC[0x100];
extern const unsigned char __lower_mapC[0x100];
extern const unsigned char __upper_mapC[0x100];
extern const unsigned short __wctype_mapC[0x100];
extern const wchar_t __wlower_mapC[0x100];
extern const wchar_t __wupper_mapC[0x100];

int __mbtowc_noconv(wchar_t*, const char*, size_t);
int __wctomb_noconv(char*, wchar_t);

struct lconv __lconv = {
    ".",      "",       "",       "",       "",       "",       "",       "", "",
    CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, "", CHAR_MAX,
    CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX,
};

struct _loc_ctype_cmpt _loc_ctyp_C = {
    "C",
    __ctype_mapC,
    __upper_mapC,
    __lower_mapC,
    __wctype_mapC,
    __wupper_mapC,
    __wlower_mapC,
    __mbtowc_noconv,
    __wctomb_noconv,
};

/* collation weight of the characters 0x20 - 0x7E: punctuation, digits, then the letters with each
   capital before its small letter */
unsigned short char_coll_tableC[] = {
    /* 0x20 - 0x27 */ 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
    /* '(' - '/' */ 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10,
    /* '0' - '7' */ 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
    /* '8' - '?' */ 0x29, 0x2A, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16,
    /* '@' - 'G' */ 0x17, 0x2B, 0x2D, 0x2F, 0x31, 0x33, 0x35, 0x37,
    /* 'H' - 'O' */ 0x39, 0x3B, 0x3D, 0x3F, 0x41, 0x43, 0x45, 0x47,
    /* 'P' - 'W' */ 0x49, 0x4B, 0x4D, 0x4F, 0x51, 0x53, 0x55, 0x57,
    /* 'X' - '_' */ 0x59, 0x5B, 0x5D, 0x18, 0x19, 0x1A, 0x1B, 0x1C,
    /* '`' - 'g' */ 0x00, 0x2C, 0x2E, 0x30, 0x32, 0x34, 0x36, 0x38,
    /* 'h' - 'o' */ 0x3A, 0x3C, 0x3E, 0x40, 0x42, 0x44, 0x46, 0x48,
    /* 'p' - 'w' */ 0x4A, 0x4C, 0x4E, 0x50, 0x52, 0x54, 0x56, 0x58,
    /* 'x' - '~' */ 0x5A, 0x5C, 0x5E, 0x1D, 0x1E, 0x1F, 0x20,
};

struct _loc_coll_cmpt _loc_coll_C = {"C", 0x20, 0x6E, 0, char_coll_tableC, NULL};

struct _loc_mon_cmpt _loc_mon_C = {
    "C",      "",       "",       "", "",       "",       "",       CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX,
    CHAR_MAX, CHAR_MAX, CHAR_MAX, "", CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX, CHAR_MAX,
};

struct _loc_num_cmpt _loc_num_C = {"C", ".", "", ""};

struct _loc_time_cmpt _loc_tim_C = {
    "C",
    "AM|PM",
    "%a %b %e %T %Y",
    "%I:%M:%S %p",
    "%m/%d/%y",
    "%T",
    "Sun|Sunday|Mon|Monday|Tue|Tuesday|Wed|Wednesday|Thu|Thursday|Fri|Friday|Sat|Saturday",
    "Jan|January|Feb|February|Mar|March|Apr|April|May|May|Jun|June|Jul|July|Aug|August|Sep|September|"
    "Oct|October|Nov|November|Dec|December",
    "",
};

struct __locale _current_locale = {
    NULL, "C", &_loc_coll_C, &_loc_ctyp_C, &_loc_mon_C, &_loc_num_C, &_loc_tim_C,
};
