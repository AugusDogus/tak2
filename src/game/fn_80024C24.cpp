#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void* fn_801BB8D8(int);
void fn_801BBA44(void*);
extern GP(char) lbl_80405780;
extern char lbl_80345F34[];
int fn_801CE3A8(void*, const char*, int);

extern F32 lbl_803471A0[];
void fn_800B66BC(char*, char*, int, char*, float);
}
struct ArgInfo { char pad[8]; signed char next; char pad2[0x2b]; GP(unsigned char) types; };

struct Ctx { char pad[0xf0]; GP(ArgInfo) args[4]; };

// Script (object, name, value): set a named property; the value is popped as int, float or
// string according to the script's next argument type (1/2/3).
extern "C" void fn_80024C24(char* a, void* b) {
    char* s = 0;
    char* o = fn_801D5FBC(a, b, 0);
    int iv = 0;
    int own1;
    char* name = fn_802AB73C(a, b, &own1);
    int own2 = 0;
    ArgInfo* ai = ((Ctx*)a)->args[(int)b];
    float fv = lbl_803471A0[0];
    switch (ai->types[ai->next]) {
    case 1: iv = fn_802AB650(a, b); break;
    case 2: fv = fn_802AB6B8(a, b); break;
    case 3: s = fn_802AB73C(a, b, &own2); break;
    default: return;
    }
    fn_800B66BC(o, name, iv, s, fv);
    if (own1 && name) delete[] name;
    if (own2 && s) delete[] s;
}
