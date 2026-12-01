/* fn_8001EBC8: exact. Matched with decompdecomp agents. */

float fn_8001EBC8(int n, float a, float b, float c, float d) {
    float range;
    float diff;
    float num;
    float den;
    int i;
    diff = c - d;
    range = b - a;
    num = diff;
    den = c;
    for (i = 1; i < n; i++) {
        num *= diff;
        den *= c;
    }
    return a + (range - (range * num) / den);
}
