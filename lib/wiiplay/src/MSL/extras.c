#include <ctype.h>
#include <string.h>

int stricmp(const char* left, const char* right) {
    signed char left_character;
    signed char right_character;

    for (;;) {
        left_character = (signed char)tolower(*left++);
        right_character = (signed char)tolower(*right++);

        if (left_character < right_character)
            return -1;

        if (left_character > right_character)
            return 1;

        if (left_character == '\0')
            return 0;
    }
}

// FE10: itoa is linked too (0x80291CEC), a wrapper of __msl_itoa, which main.dol has in an object of
// its own (0x8028E13C, itoa.c); standard MSL implementation
char* __msl_itoa(int val, char* str, int radix);

// FE10: only game code calls itoa; force_active keeps it when those callers are linked as raw words
// without relocations.
#pragma force_active on

char* itoa(int val, char* str, int radix) {
    return __msl_itoa(val, str, radix);
}

#pragma force_active reset
