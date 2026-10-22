#include "port/types.h"
extern "C" char lbl_803697B0[];
extern "C" char lbl_80369790[];
extern "C" char lbl_80369858[];
extern "C" void fn_801C0E70(char*);
extern "C" void fn_80294BF0(char*);
extern "C" void fn_802A1494(char*);
extern "C" void fn_80201F68(char*, int);
extern "C" void fn_800AC118(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_803697B0; PORT_F(GP(char), p, 0x1ac) = lbl_80369790; PORT_F(GP(char), p, 0x30) = lbl_80369858; fn_801C0E70(p + 0x448); if (PORT_F(GP(char), p, 0x424)) fn_80294BF0(PORT_F(GP(char), p, 0x424)); if (PORT_F(GP(char), p, 0x420)) fn_80294BF0(PORT_F(GP(char), p, 0x420)); if (PORT_F(GP(char), p, 0x428)) fn_802A1494(PORT_F(GP(char), p, 0x428)); fn_80201F68(p, f); }
