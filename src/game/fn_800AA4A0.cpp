#include "port/types.h"
struct E { S32 v; char pad[0x1c]; };
struct Arr { E e[64]; E& operator[](int i) { return e[i]; } };
struct T { char hdr[0x10]; Arr a; };
extern "C" T lbl_803A0E18;
extern "C" E* fn_800AA4A0(char* p) { E* e = &lbl_803A0E18.a[PORT_F(S32, p, 0x4ec)]; if (e->v != -1) return e; return PORT_F(GP(E), p, 0x4f4); }
