#include "port/types.h"
extern "C" F32 lbl_8036082C[];
extern "C" char lbl_803D613C[];
extern "C" int fn_8012A234(char*);
extern "C" char* CAvatar_GetMount(char*);
extern "C" void fn_80206750(char*, char*);
extern "C" void fn_80123828(char*);
extern "C" void fn_80120D80(char* p) { char* q = PORT_F(GP(char), p, 0xf0); if (PORT_F(S32, q, 0x538) && !PORT_F(S32, p, 0x190)) { PORT_F(F32, p, 0x174) = lbl_8036082C[0]; if (fn_8012A234(q) && PORT_F(S32, CAvatar_GetMount(PORT_F(GP(char), p, 0xf0)), 0x1fc) != 0x1a) fn_80206750(CAvatar_GetMount(PORT_F(GP(char), p, 0xf0)), lbl_803D613C); } fn_80123828(p); }
