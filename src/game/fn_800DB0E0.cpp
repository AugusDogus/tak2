#include "port/types.h"
struct P3 { S32 x, y, z; };
extern "C" F32 lbl_8035D3A8[];
extern "C" F32 lbl_8035D3AC[];
extern "C" void fn_800DB0E0(char* p) { PORT_F(P3, p, 0x5c) = PORT_F(P3, PORT_F(GP(char), p, 0x11c), 0x34); F32* d = (F32*)(p + 0x74); const F32* s = (F32*)(PORT_F(GP(char), p, 0x11c) + 0x40); float z = lbl_8035D3A8[0]; d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = z; d[4] = s[3]; d[5] = s[4]; d[6] = s[5]; d[7] = z; d[8] = s[6]; d[9] = s[7]; d[10] = s[8]; d[11] = z; d[12] = z; d[13] = z; d[14] = z; d[15] = lbl_8035D3AC[0]; PORT_F(P3, p, 0x68) = PORT_F(P3, PORT_F(GP(char), p, 0x11c), 0x64); PORT_F(F32, p, 0x4c) = z; PORT_F(F32, p, 0x58) = PORT_F(F32, p, 0xb8); }
