// ppcdiff-run: PPC_POKE=a2+0=0x612e6200,a1+0x18=0
// ppcdiff-run: PPC_POKE=a2+0=0x2e000000
// ppcdiff-run: PPC_POKE=a2+0=0x61620000
#include "port/types.h"
extern "C" {
extern GP(char) lbl_80405994;
U32 fn_80190E70(const char*);
int fn_8018E650(char*, const char*, ...);
}
struct Named { char pad[0x18]; GP(char) file; };
// Set the object's file name: strip the extension of NAME, then "<dir prefix><name>.tga".
extern "C" void fn_80306C90(Named* p, char* name)
{
    for (char* c = name; *c; c++)
        if (*c == '.') { *c = 0; break; }
    if (p->file) delete (char*)p->file;
    p->file = new char[fn_80190E70(name) + fn_80190E70(lbl_80405994) + 5];
    fn_8018E650(p->file, "%s%s.var", (char*)lbl_80405994, name);
}
