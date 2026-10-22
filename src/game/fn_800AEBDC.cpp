#include "port/types.h"
extern "C" char lbl_803686E0[];
extern "C" void fn_80294BF0(char*);
extern "C" void fn_800AEC48(void);
extern "C" void fn_8023E73C(char*, int);
extern "C" void fn_800AEBDC(char* p, int f) { char* q = PORT_F(GP(char), p, 0x7c); PORT_F(GP(char), p, 0x34) = lbl_803686E0; if (q) delete[] q; char* r = PORT_F(GP(char), p, 0xc0); if (r) fn_80294BF0(r); fn_800AEC48(); fn_8023E73C(p, f); }
