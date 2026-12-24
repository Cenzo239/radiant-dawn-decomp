/* fn_801CE174: exact. Matched with decompdecomp agents. */
typedef struct { float x, y, z; } FE10Vec801C83C4;
void fn_800E48C8(void *, void *);
void fn_800106AC(int, void (*)(void *), void *);
void fn_801CDD5C(void *);
void fn_801CDD5C(void *obj);

/* Scale of the panel (.rodata lbl_8036E9E8, lbl_8036E9F4): on the right of the screen it is mirrored. */
static const FE10Vec801C83C4 scale_right = {-1.0f, 1.0f, 1.0f};
static const FE10Vec801C83C4 scale_left = {1.0f, 1.0f, 1.0f};

void fn_801CE174(void *obj)
{
  char *p = obj;
  FE10Vec801C83C4 d;
  FE10Vec801C83C4 b;
  FE10Vec801C83C4 a;
  FE10Vec801C83C4 c;
  int limit;
  if ((*((short *) (p + 0x3a))) > 0x130)
  {
    FE10Vec801C83C4 *dst;
    a = scale_right;
    dst = (FE10Vec801C83C4 *) ((*((char **) (p + 0x30))) + 0x4c);
    if (dst)
    {
    }
    dst->x = a.x;
    dst->y = a.y;
    dst->z = a.z;
  }
  else
  {
    FE10Vec801C83C4 *dst;
    b = scale_left;
    dst = (FE10Vec801C83C4 *) ((*((char **) (p + 0x30))) + 0x4c);
    dst->x = b.x;
    dst->y = b.y;
    dst->z = b.z;
  }
  if (*((signed char *) (p + 0x40)))
  {
    fn_800106AC(0, fn_801CDD5C, p);
  }
  limit = *((short *) (p + 0x3c)) + (*((short *) (p + 0x36))) * 0x24;
  c = *((FE10Vec801C83C4 *) ((*((char **) (p + 0x30))) + 0x1c));
  if (c.y < ((float) limit))
  {
    c.y += 6.0f;
  }
  if (c.y > ((float) limit))
  {
    c.y -= 6.0f;
  }
  d = c;
  fn_800E48C8(p, &d);
}
