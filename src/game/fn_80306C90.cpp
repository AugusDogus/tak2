#include "port/types.h"
extern "C" {
extern GP(char) lbl_80405994;
U32 strlen(const char*);
int sprintf(char*, const char*, ...);
}
struct Named { char pad[0x18]; GP(char) file; };
// Set the object's file name: strip the extension of NAME, then "<dir prefix><name>.tga".
extern "C" void fn_80306C90(Named* p, char* name)
{
    for (char* c = name; *c; c++)
        if (*c == '.') { *c = 0; break; }
    if (p->file) delete (char*)p->file;
    p->file = new char[strlen(name) + strlen(lbl_80405994) + 5];
    sprintf(p->file, "%s%s.var", (char*)lbl_80405994, name);
}
