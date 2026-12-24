/* The character set of the on-screen keyboard (0x8022B620-0x8022B758, one original file): a table of one-character
 * strings and the functions the character grid (fn_8022A8A0.c, fn_8022B07C.cpp) reads it with. A row ends with "\n", a
 * tab is an empty cell, NULL ends the table. Set 0 is the only one.
 *   fn_8022B620 number of rows, fn_8022B6A0 cells of a row, fn_8022B6DC character of a cell ("\n" outside the table)
 * The table's strings are objects of their own (.sdata2); the one in fn_8022B6DC is in the file's string pool (.rodata).
 * Exact. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
#pragma pool_strings on
#pragma readonly_strings on
extern "C" {
#if TARGET_PC /* the port takes the data objects from the dtk split */
extern const char* lbl_803902B0[];
#else
#pragma push
#pragma pool_strings off
const char* lbl_803902B0[] = {
    "A", "B", "C", "D", "E", "\t", "a", "b", "c", "d", "e", "\n",
    "F", "G", "H", "I", "J", "\t", "f", "g", "h", "i", "j", "\n",
    "K", "L", "M", "N", "O", "\t", "k", "l", "m", "n", "o", "\n",
    "P", "Q", "R", "S", "T", "\t", "p", "q", "r", "s", "t", "\n",
    "U", "V", "W", "X", "Y", "\t", "u", "v", "w", "x", "y", "\n",
    "Z", ",", ".", ":", ";", "\t", "z", "?", "!", "'", "\"", "\n",
    "0", "1", "2", "3", "4", "\t", "5", "6", "7", "8", "9", "\n",
    "+", "-", "*", "/", "=", "\t", "~", "^", "`", "(", ")", "\n",
    " ", "<", ">", "[", "]", "\t", "{", "}", "\t", "\t", "\t", "\n",
    NULL,
};
#pragma pop
#endif
static inline const char** charSet(int k) {
    const char** p = NULL;
    switch (k) {
    case 0:
        p = lbl_803902B0;
        break;
    }
    return p;
}
/* Length of a row, with its "\n". `t` only keeps the walking pointer below the counter in register order. */
static inline int rowLength(int k) {
    int i = 0;
    int t = 0;
    const char** p;
    p = (const char**)t;
    switch (k) {
    case 0:
        p = lbl_803902B0;
        break;
    }
    while (*p[0] != '\n') {
        p++;
        i++;
    }
    return (s16)(i + 1);
}
int fn_8022B620(int k) {
    int c = 0;
    int n = rowLength(k);
    const char** q = charSet(k);
    while (*q != NULL) {
        q += n;
        c++;
    }
    return c;
}
int fn_8022B6A0(int k) {
    int n = 0;
    const char** t;
    t = charSet(k);
    while (**t != '\n') { t++; n++; }
    return n;
}
const char* fn_8022B6DC(int k, int x, int y) {
    int n = rowLength(k);
    const char* s = charSet(k)[x + n * y];
    if (s == NULL) return "\n";
    return s;
}
}
