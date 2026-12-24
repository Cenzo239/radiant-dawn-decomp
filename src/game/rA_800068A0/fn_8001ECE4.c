/* fn_8001ECE4: exact. Interpolation from a to b by the ratio d^n / c^n (name guessed: an ease of
 * degree n). Same shape as fn_8001EBC8: the integer parameter comes first and the base of the
 * running product has its own local. With d used directly the function is exact only as the first
 * one of its source; after any other function the two copies at the loop entry swap. */

float fn_8001ECE4(int n, float a, float b, float c, float d) {
    float range;
    float base;
    float num;
    float den;
    int i;
    range = b - a;
    base = d;
    num = base;
    den = c;
    for (i = 1; i < n; i++) {
        num *= base;
        den *= c;
    }
    return a + (range * num) / den;
}
