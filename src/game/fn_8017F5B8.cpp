#include "port/types.h"
extern "C" {
extern GP(char) lbl_804051A4;
U32 fn_80190E70(const char*);
int fn_8018E650(char*, const char*, ...);
}
struct VarFile {
    U8 pad00[0x18];
    GP(char) fileName; // 0x18
};
// Set the object's file name: strip the extension of NAME, then "<dir prefix><name>.var".
extern "C" void fn_8017F5B8(VarFile* p, char* name)
{
    for (char* c = name; *c; c++)
        if (*c == '.') { *c = 0; break; }
    if (p->fileName)
        delete p->fileName;
    p->fileName = new char[fn_80190E70(name) + fn_80190E70(lbl_804051A4) + 5];
    fn_8018E650(p->fileName, "%s%s.var", (char*)lbl_804051A4, name);
}
// ppcdiff-run: PPC_POKE=a2+0=0x612e6200,a1+0x18=0
// ppcdiff-run: PPC_POKE=a2+0=0x2e000000
// ppcdiff-run: PPC_POKE=a2+0=0x61620000
