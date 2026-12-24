#ifndef AUTO_U_800607A0_H
#define AUTO_U_800607A0_H
/* Functions the C files of 0x800607A0..0x80063A80 share with the C++ files of the same translation
 * unit, declared with the types game/rC2_8005259C/decls.h gives them (that header needs C++).
 * Include after m2c_prelude.h (u8). */
#if !TARGET_PC
struct GameData;
struct NamedThing;
void fn_80062380(struct GameData* g, void* p);
struct NamedThing* fn_8010B094(u8 id);
u8 fn_80092E10(struct NamedThing* t);
void fn_80114D00(void* p);
int fn_8013B9A8(void);
char* strcpy(char* d, const char* s);
#endif
#endif
