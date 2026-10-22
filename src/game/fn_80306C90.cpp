#include "port/types.h"
extern "C" {
extern GP(char) lbl_80405994;
extern char lbl_8038B248[];
U32 fn_80190E70(const char*);
int fn_8018E650(char*, const char*, ...);
}
// Set the object's file name: strip the extension of NAME, then "<dir prefix><name>" via the format at lbl_8038B248.
extern "C" void fn_80306C90(char* p, char* name)
{
    for (char* c = name; *c; c++)
        if (*c == '.') { *c = 0; break; }
    if (PORT_F(GP(char), p, 0x18))
        delete PORT_F(GP(char), p, 0x18);
    PORT_F(GP(char), p, 0x18) = new char[fn_80190E70(name) + fn_80190E70(lbl_80405994) + 5];
    fn_8018E650(PORT_F(GP(char), p, 0x18), lbl_8038B248, (char*)lbl_80405994, name);
}
// ppcdiff-run: PPC_POKE=a2+0=0x612e6200,a1+0x18=0
// ppcdiff-run: PPC_POKE=a2+0=0x2e000000
// ppcdiff-run: PPC_POKE=a2+0=0x61620000
