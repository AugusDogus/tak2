// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" F32 lbl_80365D84[]; extern "C" F32 lbl_80365D88[];
extern "C" char lbl_80365D54[]; extern "C" char lbl_80365D64[]; extern "C" char lbl_80365D74[];
extern "C" void fn_801C0BD0(char*, char*, int, float, float);
extern "C" void fn_8028D774(char*, char*, int, int, int, int, float, float, float, float, int, int, int, int);
extern "C" void fn_801784C4(char*); extern "C" void fn_802D3300(char*, int, int, int, int); extern "C" void fn_802D2A60(char*);
extern "C" void fn_80177154(char* p) { float z = lbl_80365D84[0]; PORT_F(F32, p, 0xa18) = z; if (!(PORT_F(F32, p, 0xa28) >= z)) PORT_F(F32, p, 0xa28) = z; S32 s = PORT_F(S32, p, 0x964); if (s) fn_801C0BD0(lbl_80365D54, PORT_F(GP(char), p, 0), 0, lbl_80365D88[0], z); else { fn_801C0BD0(lbl_80365D64, PORT_F(GP(char), p, 0), 0, lbl_80365D88[0], z); fn_8028D774(lbl_80365D74, PORT_F(GP(char), p, 0) + 0x34, 0, 0, 0, 0, z, lbl_80365D88[0], lbl_80365D88[0], lbl_80365D88[0], 0, -1, s, s); } char* t = p + 0x748; fn_801784C4(p + 0xa5c); float z2 = lbl_80365D84[0]; PORT_F(F32, p, 0xa00) = z2; fn_802D3300(t, 0xff, 0x20, 0x20, 0xff); fn_802D2A60(t); PORT_F(F32, p, 0x938) = z2; }
