#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // globals 2
extern S32 lbl_803D5298[];
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
int fn_8005383C(void*, const char*);    // level index by name
void fn_80054A80(void*, int, const char*, int);
}

// Script (level name, entry name): fn_80054A80(level table, level, entry, 2).
extern "C" void fn_8001BAB4(char* a, void* b) {
    int own1, own2;
    char* level = fn_802AB73C(a, b, &own1);
    char* entry = fn_802AB73C(a, b, &own2);
    char* g = lbl_80404EDC;
    fn_80054A80(g + 0x15c, fn_8005383C(g, level), entry, 2);
    if (own1 && level) delete[] level;
    if (own2 && entry) delete[] entry;
}
