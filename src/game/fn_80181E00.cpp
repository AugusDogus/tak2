#include "port/types.h"
extern "C" void CMenuItem_dtor(char*, int);
extern "C" void CTextItem_dtor(char*, int);
extern "C" void fn_80181E00(char* p, int f) { CMenuItem_dtor(p + 0x85c, 2); CMenuItem_dtor(p + 0x6c0, 2); CMenuItem_dtor(p + 0x524, 2); CMenuItem_dtor(p + 0x388, 2); CTextItem_dtor(p + 0x19c, 2); CMenuItem_dtor(p, f); }
