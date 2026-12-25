#include "port/types.h"
// String object (vptr +0x8).
struct Text {
    S32 cap;
    GP(char) buf;
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual char* Str();   // +0x48
};
// Character i of the string, 0 when there is none.
extern "C" int EzString__GetChar(Text* t, int i)
{
    char* s = t->Str();
    if (s) return s[i];
    return 0;
}
