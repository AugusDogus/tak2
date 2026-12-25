#include "port/types.h"
extern "C" char lbl_803C5DEC[];
extern "C" char lbl_80368448[];
extern "C" char lbl_803684F0[];
extern "C" char lbl_80368510[];
extern "C" void fn_80201DFC(char*, char*);
extern "C" char* fn_800AEB94(char*);
extern "C" char* fn_800AD730(char* p) { fn_80201DFC(p, lbl_803C5DEC); PORT_F(GP(char), p, 0x190) = lbl_80368448; PORT_F(GP(char), p, 0x1ac) = lbl_803684F0; PORT_F(GP(char), p, 0x30) = lbl_80368510; fn_800AEB94(p + 0x410); return p; }
