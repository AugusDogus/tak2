#include "port/types.h"
struct X { char d[0x18]; virtual ~X(); };
extern "C" char lbl_8038B8D0[]; extern "C" char lbl_8038B4E0[]; extern "C" char lbl_80384500[];
extern "C" void fn_802EA61C(char*, int); extern "C" void fn_802C0BD8(char*, int); extern "C" void fn_8029B3C8(char*, int); extern "C" void fn_801BAC74(char*);
extern "C" void fn_80309BD0(char* p, int f) { PORT_F(GP(char), p, 0) = lbl_8038B8D0; char* o = PORT_F(GP(char), p, 0x94); if (o) { fn_802EA61C(o + 0xc, 2); operator delete(o); } delete PORT_F(GP(X), p, 0xa8); PORT_F(S32, p, 0xa8) = 0; if (PORT_F(GP(char), p, 0xac)) fn_802C0BD8(PORT_F(GP(char), p, 0xac), 3); PORT_F(S32, p, 0xac) = 0; if (PORT_F(GP(char), p, 0xa4)) delete[] PORT_F(GP(char), p, 0xa4); PORT_F(S32, p, 0xa4) = 0; PORT_F(GP(char), p, 0) = lbl_8038B4E0; fn_8029B3C8(PORT_F(GP(char), p, 0x40), 0); fn_801BAC74(PORT_F(GP(char), p, 0x40)); fn_801BAC74(PORT_F(GP(char), p, 0x44)); PORT_F(GP(char), p, 0) = lbl_80384500; if (f & 1) operator delete(p); }
