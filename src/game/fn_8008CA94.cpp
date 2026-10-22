#include "port/types.h"
extern "C" const F32 lbl_803D5278[];
extern "C" const F32 lbl_80355904[];
extern "C" const F32 lbl_80355908[];
extern "C" char lbl_803D613C[];
extern "C" void fn_8008D7F0(char*, char*);
extern "C" void fn_801E4F90(char*);
extern "C" void fn_8008CA94(char* p) { if (PORT_F(S32, p, 0x75c)) { float t = PORT_F(F32, p, 0x790) - lbl_803D5278[0]; PORT_F(F32, p, 0x790) = t; if (!(t > lbl_80355904[0])) fn_8008D7F0(p, lbl_803D613C); } if (PORT_F(S32, p, 0x73c) && PORT_F(F32, p, 0x58c) == lbl_80355908[0]) fn_8008D7F0(p, lbl_803D613C); fn_801E4F90(p); }
// ppcdiff-run: PPC_POKE=a1+0x73c=1,a1+0x58c=0x3f800000,a1+0x75c=0
// ppcdiff-run: PPC_POKE=a1+0x75c=1,a1+0x790=0x40000000
