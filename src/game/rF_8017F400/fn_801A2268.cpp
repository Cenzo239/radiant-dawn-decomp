/* fn_801A2268: help text line splitter. Exact (round m2, m2-b): the three line clears are a loop k < 3 (unrolled by the compiler). */
#include "game/rF_8017F400/u_8019FF0C.h"

#pragma auto_inline off

extern "C" {

extern int fn_800CA3DC(const char* s, int n, f32 scale);

void fn_801A2268(HelpWin* h, const char* s)
{
    int col;
    int n;
    int maxw;
    {int k; for (k = 0; k < 3; k++) h->line[k][0] = 0;}
    maxw = 0;
    col = 0;
    n = 0;
    for (;;) {
        if ((s[0] == 2 && s[1] == 'm' && s[2] == 'c') || (s[0] == 2 && s[1] == 'm' && s[2] == 'd')) {
            s += 3;
            continue;
        }
        if (*s == 0 || *s == '\n') {
            int w;
            h->line[n][col] = 0;
            w = fn_800CA3DC(h->line[n], -1, 1.0f);
            n++;
            if (w > maxw) {
                maxw = w;
            }
            if (*s == 0) {
                break;
            }
            col = 0;
            s++;
            continue;
        }
        h->line[n][col++] = *s;
        s++;
    }
    h->nlines = n;
    h->maxw = maxw;
}

}
