#include "port/types.h"
struct E { GP(char) o; char pad[0x14]; };
struct Arr { GP(E) d; S32 n; S32 Count() { return n; } E& operator[](int i) { return d[i]; } };
extern "C" void CEnemy_SetState(char*, int);
extern "C" void fn_800DA868(char* p, int v, int a, int b) { for (int i = 0; i < ((Arr*)(p + 4))->Count(); i++) { if (a != -1 && PORT_F(S32, (*(Arr*)(p + 4))[i].o, 0x824) != a) continue; if (b != -1 && PORT_F(S32, (*(Arr*)(p + 4))[i].o, 0x928) != b) continue; CEnemy_SetState((*(Arr*)(p + 4))[i].o, v); } }
