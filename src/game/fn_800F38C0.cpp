#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" void fn_801CA6EC(char*, int, int, char*, int);
extern "C" void fn_802523D0(char*);
extern "C" void fn_80294BF0(char*);
extern "C" void fn_800F4164(char*);
extern "C" void fn_800F38C0(char* p) { int z = 0; PORT_F(S32, p, 0x62c) = z; PORT_F(S32, p, 0x654) = z; PORT_F(S32, p, 0x67c) = 1; fn_801CA6EC(lbl_803D5340, 0x20013, 0, p, 0); fn_802523D0(p); char* q = PORT_F(GP(char), p, 0x704); if (q) { fn_80294BF0(q); PORT_F(S32, p, 0x704) = z; } fn_800F4164(p); }
