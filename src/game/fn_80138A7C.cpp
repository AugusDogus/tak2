#include "port/types.h"
extern "C" char lbl_80361968[];
extern "C" char lbl_80361970[];
extern "C" char lbl_80361984[];
extern "C" F32 lbl_8036198C[];
extern "C" char* fn_8023B9F8(char*, char*);
extern "C" int fn_80286054(char*, char*, char*, float, float);
extern "C" void fn_80138A7C(char* p) { char* e = fn_8023B9F8(PORT_F(GP(char), p, 0), lbl_80361968); if (e && !PORT_F(S32, p, 0x2974)) PORT_F(S32, p, 0x2974) = fn_80286054(lbl_80361970, PORT_F(GP(char), p, 0), e, lbl_8036198C[0], lbl_8036198C[0]); e = fn_8023B9F8(PORT_F(GP(char), p, 0), lbl_80361984); if (e && !PORT_F(S32, p, 0x2978)) PORT_F(S32, p, 0x2978) = fn_80286054(lbl_80361970, PORT_F(GP(char), p, 0), e, lbl_8036198C[0], lbl_8036198C[0]); }
