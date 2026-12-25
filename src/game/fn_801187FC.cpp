#include "port/types.h"
typedef int (*Map)(int);
extern "C" int CActor_StartAnimation(char*, int, int, int, int);
struct A { S32 v[1]; S32& operator[](int i) { return v[i]; } };
static inline bool Has(char* o, int c) { bool r = true; if (!(*(A*)(o + 0xf0))[c]) r = false; return r; }
extern "C" int CAvatar_StartAnimation(char* p, int id, int a, int b, int c, int chk) { if (PORT_F(S32, p, 0x210) > 2) return 0; if (chk && PORT_F(U32, p, 0x1cc)) { int r = PORT_FNAT(int, (int), p, 0x1cc)(id); if (r == -1) return 0; id = (U16)r; } if (!Has(PORT_F(GP(char), p, 0x80), c)) return 0; return CActor_StartAnimation(p, id, a, b, c); }
