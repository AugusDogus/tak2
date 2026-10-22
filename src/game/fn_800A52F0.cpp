#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a2=0x92100000 PPC_POKE=0x803C5D5C=0x10,0x803C5D60=0xf0,0x92100000=0x10
// ppcdiff-run: PPC_ARGS=a2=0x92100000 PPC_POKE=0x803C5D5C=0x10,0x803C5D60=0xf0,0x92100000=0x10 PPC_FEWVALS=3
extern "C" U32 lbl_803C5D5C[];
extern "C" F32 lbl_8035A634[]; extern "C" F32 lbl_8035A638[]; extern "C" F32 lbl_8035A63C[]; extern "C" F32 lbl_8035A640[];
extern "C" void fn_80207ACC(char*, char*);
extern "C" void fn_800A4D44(char*, char*);
extern "C" void fn_800A52F0(char* p, char* o) { fn_80207ACC(p, o); if ((PORT_F(U32, o, 0) & lbl_803C5D5C[1]) != lbl_803C5D5C[0]) return; PORT_F(GP(char), p, 0x410) = o; PORT_F(S32, p, 0x414) = 0; PORT_F(U32, p, 0x768) |= 0x80000000; fn_800A4D44(p, o + 0x34); float a = lbl_8035A634[0], b = lbl_8035A638[0], c = lbl_8035A63C[0], d = lbl_8035A640[0]; for (int j = 0; j <= 1; j++) for (int k = 0; k < 2; k++) { F32* B = (F32*)(p + 0x488 + j * 0x90) + k; if (!(B[8] <= B[0])) B[2] = a; else B[2] = b; if (!(B[10] <= B[4])) B[6] = c; else B[6] = d; } }
