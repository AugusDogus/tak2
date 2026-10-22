#include "port/types.h"
struct P8 { S32 a, b; };
extern "C" P8 lbl_80363BD0;
extern "C" F32 lbl_80363BD8[];
extern "C" void fn_80150BE0(char*, char*);
extern "C" void fn_8014AB68(char*);
extern "C" void fn_80123B04(char*);
static inline void Bind(char* p, char* s, int off) { PORT_F(GP(char), s, 8) = p; PORT_F(P8, s, 0xc) = lbl_80363BD0; PORT_F(GP(char), PORT_F(GP(char), p, 0), off) = s; }
extern "C" void fn_8014C280(char* p) { PORT_F(S32, p, 0x57c) = 0; Bind(p, p + 0x4f8, 0x3cc); Bind(p, p + 0x510, 0x3d0); Bind(p, p + 0x528, 0x3d4); Bind(p, p + 0x540, 0x404); fn_80150BE0(p + 8, PORT_F(GP(char), p, 0) + 0x22c); PORT_F(F32, p, 0x5f0) = lbl_80363BD8[0]; fn_8014AB68(p + 0xb8); fn_80123B04(p + 0x314); }
