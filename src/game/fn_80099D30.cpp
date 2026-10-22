#include "port/types.h"
extern "C" char lbl_8036DD90[];
extern "C" char lbl_8036DD70[];
extern "C" char lbl_8036DCA0[];
extern "C" char lbl_8036DE38[];
extern "C" char lbl_803D5340[];
extern "C" void fn_80294BF0(char*);
extern "C" void fn_801CA81C(char*, int, char*, char*, int);
extern "C" void fn_801E44C8(char*, int);
extern "C" void fn_80099D30(char* p, int f) { char* q = PORT_F(GP(char), p, 0x5ec); PORT_F(GP(char), p, 0x190) = lbl_8036DD90; PORT_F(GP(char), p, 0x1ac) = lbl_8036DD70; PORT_F(GP(char), p, 0x4ac) = lbl_8036DCA0; PORT_F(GP(char), p, 0x30) = lbl_8036DE38; if (q) fn_80294BF0(q); int h = PORT_F(S32, p, 0x5cc); if (h) fn_801CA81C(lbl_803D5340, 0x23, p, p, h); fn_801E44C8(p, f); }
