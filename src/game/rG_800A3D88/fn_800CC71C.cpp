/* fn_800CB69C with one of the fonts 0, 2, 3, 4 and 5 instead of the one in use. */
#include "game/rG_800A3D88/textfont.h"

extern "C" {

void fn_800CB69C(f32 x, f32 y, f32 z, f32 scale, f32 slant, s16 shadowW, s16 outlineW, u8 alpha, TextRgba* top,
                 TextRgba* bottom, TextRgba* shadow, TextRgba* outline, char* s);

#pragma use_lmw_stmw on

void fn_800CC71C(f32 x, f32 y, f32 z, f32 scale, f32 slant, s16 shadowW, s16 outlineW, u8 alpha, TextRgba* top,
                 TextRgba* bottom, TextRgba* shadow, TextRgba* outline, char* s) {
    int prev = UseFont(0);
    fn_800CB69C(x, y, z, scale, slant, shadowW, outlineW, alpha, top, bottom, shadow, outline, s);
    if (prev == -1) prev = 0;
    UseFont(prev);
}

void fn_800CC8AC(f32 x, f32 y, f32 z, f32 scale, f32 slant, s16 shadowW, s16 outlineW, u8 alpha, TextRgba* top,
                 TextRgba* bottom, TextRgba* shadow, TextRgba* outline, char* s) {
    int prev = UseFont(2);
    fn_800CB69C(x, y, z, scale, slant, shadowW, outlineW, alpha, top, bottom, shadow, outline, s);
    if (prev == -1) prev = 0;
    UseFont(prev);
}

void fn_800CCA3C(f32 x, f32 y, f32 z, f32 scale, f32 slant, s16 shadowW, s16 outlineW, u8 alpha, TextRgba* top,
                 TextRgba* bottom, TextRgba* shadow, TextRgba* outline, char* s) {
    int prev = UseFont(3);
    fn_800CB69C(x, y, z, scale, slant, shadowW, outlineW, alpha, top, bottom, shadow, outline, s);
    if (prev == -1) prev = 0;
    UseFont(prev);
}

void fn_800CCBCC(f32 x, f32 y, f32 z, f32 scale, f32 slant, s16 shadowW, s16 outlineW, u8 alpha, TextRgba* top,
                 TextRgba* bottom, TextRgba* shadow, TextRgba* outline, char* s) {
    int prev = UseFont(4);
    fn_800CB69C(x, y, z, scale, slant, shadowW, outlineW, alpha, top, bottom, shadow, outline, s);
    if (prev == -1) prev = 0;
    UseFont(prev);
}

void fn_800CCD5C(f32 x, f32 y, f32 z, f32 scale, f32 slant, s16 shadowW, s16 outlineW, u8 alpha, TextRgba* top,
                 TextRgba* bottom, TextRgba* shadow, TextRgba* outline, char* s) {
    int prev = UseFont(5);
    fn_800CB69C(x, y, z, scale, slant, shadowW, outlineW, alpha, top, bottom, shadow, outline, s);
    if (prev == -1) prev = 0;
    UseFont(prev);
}

}
