#include "port/types.h"
extern "C" char lbl_8036BE68[]; extern "C" char lbl_8036D610[]; extern "C" char lbl_8036BF48[]; extern "C" char lbl_8036BF28[]; extern "C" char lbl_8036BF08[]; extern "C" char lbl_8036BEE8[];
extern "C" void fn_8014A984(char*, int, char*); extern "C" void fn_801238AC(char*, int, char*);
static inline void Sub(char* p, int off, char* vt) { char* t = p + off; PORT_F(GP(char), t, 4) = lbl_8036D610; PORT_F(S32, p, off) = 0; PORT_F(GP(char), t, 4) = vt; PORT_F(S32, t, 0xc) = 0; PORT_F(S32, t, 0x10) = 0; PORT_F(S32, t, 8) = 0; }
extern "C" char* fn_8014C13C(char* p, int a) { PORT_F(S32, p, 0) = a; PORT_F(GP(char), p, 4) = lbl_8036BE68; fn_8014A984(p + 0xb8, a, p); fn_801238AC(p + 0x314, a, p); Sub(p, 0x4f8, lbl_8036BF48); Sub(p, 0x510, lbl_8036BF28); Sub(p, 0x528, lbl_8036BF08); Sub(p, 0x540, lbl_8036BEE8); PORT_F(S32, p, 0x560) = 3; PORT_F(S32, p, 0x5f4) = 0; PORT_F(S32, p, 0x5e0) = 0; return p; }
