#include "port/types.h"
extern "C" GP(char) lbl_80405070;
extern "C" int fn_800A0774(char*, char*);
extern "C" void fn_8009FE5C(char*, char*);
extern "C" int fn_80190D44(char*, char*);
extern "C" char* fn_8009FBBC(void*);
extern "C" void fn_8009FF30(char*, char*, int);
extern "C" void fn_800A07A8(char*, char*);
extern "C" char* fn_8009FC94(char* name, char* path, int c) { char* n; for (n = lbl_80405070; n; n = PORT_F(GP(char), n, 4)) if (fn_800A0774(n, name)) return n; char key[16]; fn_8009FE5C(path, key); for (n = lbl_80405070; n; n = PORT_F(GP(char), n, 4)) if (!fn_80190D44(n + 0xc, key)) goto found; n = fn_8009FBBC(operator new(0xec)); { char* h = lbl_80405070; PORT_F(S32, n, 0) = 0; PORT_F(GP(char), n, 4) = h; } lbl_80405070 = n; fn_8009FF30(n, key, c); found: fn_800A07A8(n, name); return n; }
// ppcdiff-run: PPC_POKE=0x80405070=0
// ppcdiff-run: PPC_POKE=0x80405070=0x92000000,0x92000004=0 PPC_RET=fn_800A0774=1
// ppcdiff-run: PPC_POKE=0x80405070=0x92000000,0x92000004=0 PPC_RET=fn_800A0774=0,fn_80190D44=0
// ppcdiff-run: PPC_POKE=0x80405070=0x92000000,0x92000004=0 PPC_RET=fn_800A0774=0,fn_80190D44=1
