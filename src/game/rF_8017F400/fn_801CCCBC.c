/* fn_801CCCBC: exact. Matched with decompdecomp agents. */
float fn_8001ECE4(int, float, float, float, float);
void fn_803128AC(void *, float, float, float);
void fn_80312378(const void *, const void *, void *);
#pragma inline_depth(2)

int fn_801CCCBC(unsigned char *node, unsigned char *matrices, int depth, float t) {
    float m[3][4];
    unsigned char *target;
    int start = depth;
    float end;
    float begin;
    if (*(unsigned char **)(node + 8) == 0) return depth;
    depth++;
    end = (float)fn_801CCCBC(*(unsigned char **)(node + 8), matrices, depth, t);
    begin = (float)start;
    t = fn_8001ECE4(2, t, 0.0f, end, begin);
    fn_803128AC(m, 0.0f, t, 0.0f);
    target = matrices + (*(unsigned int *)(node + 0xec) >> 20) * 0x30;
    fn_80312378(m, target, target);
    return start;
}
