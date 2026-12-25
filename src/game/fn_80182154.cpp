#include "port/types.h"
extern "C" void CTextItem_dtor(char*, int);
extern "C" void CMenuItem_dtor(char*, int);
extern "C" void fn_80043D10(char*, int);
extern "C" void fn_80182154(char* p, int x) { char* b = p + 0x40000; CTextItem_dtor(b + 0x6804, 2); CMenuItem_dtor(b + 0x6668, 2); fn_80043D10(p, x); }
