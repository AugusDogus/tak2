#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Str5 { char c[5]; };
extern "C" {
extern Str5 lbl_8037A640[];               // "real"
int fn_80190E70(const char*);            // strlen
void fn_80190DEC(char*, const char*);    // strcpy
}
// Set the variable's format/type string (+0x44), "real" when none is given.
extern "C" void fn_801C4968(char* v, const char* s)
{
    if (s && *s) {
        F(char*, v, 0x44) = new char[fn_80190E70(s) + 1];
        fn_80190DEC(F(char*, v, 0x44), s);
    } else {
        F(char*, v, 0x44) = new char[5];
        *(Str5*)F(char*, v, 0x44) = lbl_8037A640[0];
    }
}
