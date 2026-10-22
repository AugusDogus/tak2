#include "port/types.h"
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_801187FC(char*, int, int, int, int, int);
static inline bool Both(char* q) { bool r = false; if (PORT_F(S32, q, 0x2824) && PORT_F(S32, q, 0x2850)) r = true; return r; }
extern "C" void fn_801591CC(char* p) { if (Both(PORT_F(GP(char), p, 0xf0))) return; char* q = PORT_F(GP(char), p, 0xf0); if (PORT_F(S32, q, 0x282c) != PORT_F(S32, lbl_80404F64, 0x38ec) && PORT_F(S32, q, 0x2824)) fn_801187FC(PORT_F(GP(char), p, 0), 0x300, 0, 0, 0, 1); }
