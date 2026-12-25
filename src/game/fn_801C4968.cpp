#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Str5 { char c[5]; };
extern "C" {
extern Str5 lbl_8037A640[];               // "real"
int strlen(const char*);            // strlen
int strcpy(char*, const char*);    // strcpy
}
// Set the variable's format/type string (+0x44), "real" when none is given.
extern "C" void VarRealUnit__SetUnitName(char* v, const char* s)
{
    if (s && *s) {
        F(char*, v, 0x44) = new char[strlen(s) + 1];
        strcpy(F(char*, v, 0x44), s);
    } else {
        F(char*, v, 0x44) = new char[5];
        *(Str5*)F(char*, v, 0x44) = lbl_8037A640[0];
    }
}
