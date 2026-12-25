#include "port/types.h"
struct P3 { S32 x, y, z; };
struct TId { U32 id, mask; };
struct S { GP(char) a; P3 c; P3 d; S32 r; };
extern "C" TId kClass_Mover[]; extern "C" TId kClass_Catapult[]; extern "C" char gEvents[];
static inline bool IsA(char* o, TId& t) { return (PORT_F(U32, o, 0) & t.mask) == t.id; }
extern "C" void CEventDispatcher_SendTo(char*, int, S*, char*, char*);
extern "C" int fn_8009B394(char* a, char* b, P3* c, P3* d) { PORT_TEMP0(S, s); S* ps = &s; s.a = a; s.c = *c; s.d = *d; s.r = 0; CEventDispatcher_SendTo(gEvents, 0x30074, ps, a, b); if (!s.r) { if (IsA(b, kClass_Mover[0])) { if (PORT_F(GP(char), b, 0x578)) CEventDispatcher_SendTo(gEvents, 0x30074, ps, a, PORT_F(GP(char), b, 0x578)); } else if (IsA(b, kClass_Catapult[0])) { if (PORT_F(GP(char), b, 0x2bbc)) CEventDispatcher_SendTo(gEvents, 0x30074, ps, a, PORT_F(GP(char), b, 0x2bbc)); } } return s.r; }
