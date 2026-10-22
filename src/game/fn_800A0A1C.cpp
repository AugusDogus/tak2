#include "port/types.h"
extern "C" char lbl_803692A8[];
extern "C" char lbl_80369368[];
extern "C" char lbl_80379690[];
extern "C" char lbl_80379750[];
extern "C" void fn_80294BF0(char*);
extern "C" void fn_801B2934(char*, int);
extern "C" void fn_8025013C(char*, int);
extern "C" void fn_800A0A1C(char* p, int f) { char* q = PORT_F(GP(char), p, 0x36c); PORT_F(GP(char), p, 0x190) = lbl_803692A8; PORT_F(GP(char), p, 0x30) = lbl_80369368; if (q) fn_80294BF0(q); PORT_F(GP(char), p, 0x190) = lbl_80379690; PORT_F(GP(char), p, 0x30) = lbl_80379750; fn_801B2934(p + 0x190, 0); fn_8025013C(p, f); }
