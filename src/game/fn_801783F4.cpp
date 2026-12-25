#include "port/types.h"
extern "C" void fn_80178570(char*, float);
extern "C" void fn_801788B0(char*, int);
extern "C" void fn_801783F4(char* p, float t, int a, int f) { if (f) fn_80178570(p, t); else {  if (PORT_F(GP(char), p, 0x164)) { char* l = PORT_F(GP(char), p, 0x164); while (PORT_F(GP(char), l, 0x24)) l = PORT_F(GP(char), l, 0x24); char* q = PORT_F(GP(char), p, 0x164); if (q) while (PORT_F(GP(char), q, 0x24) && PORT_F(GP(char), q, 0x24) != l) q = PORT_F(GP(char), q, 0x24); if (q == l) q = 0; if (PORT_F(GP(char), p, 0x164) == l) PORT_F(GP(char), p, 0x164) = 0; else PORT_F(GP(char), q, 0x24) = 0; delete l; } }  PORT_F(S32, p, 0x5c) = 0; PORT_F(S32, p, 0) = 0; PORT_F(S32, p, 4) = 0; fn_801788B0(p, a); }
