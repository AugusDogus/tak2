#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" F32 lbl_80360820[];
extern "C" int fn_802ABEEC(char*, int);
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" char* fn_8012A2F0(char*);
extern "C" char* fn_8012A244(char*);
extern "C" void fn_801CA6EC(char*, int, int, char*, char*);
extern "C" void fn_80120AA4(char* p) { char* q = PORT_F(GP(char), p, 0xf0); if (!PORT_F(S32, q, 0x538)) return; if (PORT_F(S32, p, 0x194)) { int k = (S16)fn_802ABEEC(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0); if ((k & ~0xff) == 0x2b00) return; PORT_F(F32, p, 0x188) = lbl_80360820[0]; fn_801187FC(PORT_F(GP(char), p, 0), 0x2b00, 1, 1, 0, 1); PORT_F(S32, p, 0x190) = 1; fn_801CA6EC(lbl_803D5340, 0x2006c, 0, p, fn_8012A2F0(PORT_F(GP(char), p, 0xf0))); if (fn_8012A244(PORT_F(GP(char), p, 0xf0)) && PORT_F(S32, fn_8012A244(PORT_F(GP(char), p, 0xf0)), 0x1fc) == 0x1a) PORT_F(S32, p, 0x190) = 0; } else fn_801CA6EC(lbl_803D5340, 0x2006c, 0, p, fn_8012A2F0(q)); }
