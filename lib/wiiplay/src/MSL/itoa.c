/* FE10 port: main.dol has __msl_itoa in an object of its own, between file_io.c and FILE_POS.c
   (0x8028E13C-0x8028E22C); itoa itself is a wrapper in the extras object (extras.c, 0x80291CEC).
   Standard MSL implementation. The original object has an exception table entry (extab/extabindex)
   for __msl_itoa. */
#include <string.h>

#pragma exceptions on

// FE10: main.dol has no copy of this function, it is inlined into __msl_itoa
static inline char* __msl_strrev(char* str) {
    int SmallIndex = 0;
    int BigIndex = strlen(str) - 1;

    while (SmallIndex < BigIndex) {
        char Temp = str[SmallIndex];

        str[SmallIndex] = str[BigIndex];
        str[BigIndex] = Temp;

        SmallIndex++;
        BigIndex--;
    }

    return str;
}

char* __msl_itoa(int val, char* str, int radix) {
    char IsNegative = 0;
    unsigned int theNum = val;
    int StrIndex = 0;

    if (val < 0) {
        theNum = -val;
        IsNegative = 1;
    }

    do {
        int CurDigit = theNum % radix;
        if (CurDigit > 9) {
            str[StrIndex++] = CurDigit + 'A' - 10;
        } else {
            str[StrIndex++] = CurDigit + '0';
        }
        theNum /= radix;
    } while (theNum);

    if (IsNegative) {
        str[StrIndex++] = '-';
    }

    str[StrIndex++] = 0;
    __msl_strrev(str);
    return str;
}
