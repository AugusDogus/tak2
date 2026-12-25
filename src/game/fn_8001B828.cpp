#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern char lbl_803D5340[];             // message dispatcher
void fn_8010F108(void*, int);
int fn_801187FC(void*, int, int, int, int, int);
void fn_801CA6EC(void*, int, void*, void*, void*);
}

// Script (object): fn_8010F108(object, 0), fn_801187FC(object, 0x3600, 1, 1, 0, 1), broadcast
// message 0xa0096 and set object +0x210 = 3.
extern "C" void fn_8001B828(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_8010F108(o, 0);
    fn_801187FC(o, 0x3600, 1, 1, 0, 1);
    fn_801CA6EC(lbl_803D5340, 0xa0096, 0, a, 0);
    F(int, o, 0x210) = 3;
}
