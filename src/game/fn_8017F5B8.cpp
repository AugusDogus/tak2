#include "port/types.h"
extern "C" {
extern GP(char) lbl_804051A4;
U32 strlen(const char*);
int sprintf(char*, const char*, ...);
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
    p->fileName = new char[strlen(name) + strlen(lbl_804051A4) + 5];
    sprintf(p->fileName, "%s%s.var", (char*)lbl_804051A4, name);
}
