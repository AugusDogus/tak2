#include "port/types.h"
struct Pg { char d[0x198]; virtual ~Pg(); };
extern "C" char lbl_8036A1F8[];
extern "C" char lbl_8036A328[];
#define SAFE_DELETE(p) if (p) { delete (p); (p) = 0; }
extern "C" void fn_800EF4DC(char* p, int f) { PORT_F(GP(char), p, 0xc) = lbl_8036A1F8; SAFE_DELETE(PORT_F(GP(Pg), p, 0x20)); SAFE_DELETE(PORT_F(GP(Pg), p, 0x1c)); PORT_F(GP(char), p, 0xc) = lbl_8036A328; if (f & 1) operator delete(p); }
