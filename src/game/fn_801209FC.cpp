#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" F32 lbl_8036081C[];
extern "C" F32 lbl_803D527C[];
extern "C" char* fn_8012A2F0(char*);
extern "C" void fn_801CA6EC(char*, int, int, char*, char*);
extern "C" char* fn_8012A244(char*);
extern "C" void fn_8011F860(char*);
extern "C" void fn_801209FC(char* p) { char* q = PORT_F(GP(char), p, 0xf0); if (!PORT_F(S32, q, 0x538)) return; fn_801CA6EC(lbl_803D5340, 0x20018, 0, p, fn_8012A2F0(q)); if (!fn_8012A244(PORT_F(GP(char), p, 0xf0))) return; if (PORT_F(S32, fn_8012A244(PORT_F(GP(char), p, 0xf0)), 0x1fc) != 0x1a) return; if (!(lbl_803D527C[0] < PORT_F(F32, p, 0x1a0) + lbl_8036081C[0])) fn_8011F860(p); }
