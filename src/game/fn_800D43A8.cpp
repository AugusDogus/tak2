#include "port/types.h"
#include "math/vec.h"
extern "C" GP(char) lbl_80405778;
extern "C" U32 lbl_803C5E5C[];
static inline char* Next(char* l, char* e) { if (e) return PORT_F(GP(char), e, 0x14); else return PORT_F(GP(char), l, 0x2c); }
extern "C" int fn_800D43A8(char* p, float r) { int n = 0; char* l = lbl_80405778; for (char* e = PORT_F(GP(char), l, 0x2c); e; e = Next(lbl_80405778, e)) { char* o = PORT_F(GP(char), e, 0);  int t3 = ((*(U32*)(o + 0)) & lbl_803C5E5C[1]) == lbl_803C5E5C[0]; if (t3 && PORT_F(S32, o, 0x1fc) == 0x67) { int t2 = 0x34; Vec3f* t4 = (Vec3f*)(p + 0x34); Vec3f d = *t4 - *(Vec3f*)(o + 0x34); Vec3f* pd = &d; if (!(d.x * d.x + pd->z * pd->z >= r * r)) n++; } } return n; }
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=100.0 PPC_POKE=0x80405778=0x92000000,0x9200002c=0x92100000,0x92100000=0x92200000,0x92100014=0x92110000,0x92110000=0x92300000,0x92110014=0,0x803C5E5C=7,0x803C5E60=0xff,0x92200000=7,0x922001fc=0x67,0x92200034=0,0x92200038=0,0x9220003c=0,0x92500034=0x41200000,0x92500038=0,0x9250003c=0,0x92300000=7,0x923001fc=0x67,0x92300034=0x44000000,0x92300038=0,0x9230003c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=100.0 PPC_POKE=0x80405778=0x92000000,0x9200002c=0x92100000,0x92100000=0x92200000,0x92100014=0,0x803C5E5C=7,0x803C5E60=0xff,0x92200000=6,0x922001fc=0x67
// ppcdiff-run: PPC_ARGS=a1=0x92500000,f1=100.0 PPC_POKE=0x80405778=0x92000000,0x9200002c=0x92100000,0x92100000=0x92200000,0x92100014=0,0x803C5E5C=7,0x803C5E60=0xff,0x92200000=7,0x922001fc=0x66
// ppcdiff-run: PPC_POKE=0x80405778=0x92000000,0x9200002c=0
