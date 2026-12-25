#include "port/types.h"
extern "C" unsigned strlen(char*);
extern "C" int strcpy(char*, char*);
extern "C" int MemoryCard__SetFileName(char* p, char* s) { if (strlen(s) > 0x1f) return 11; strcpy(PORT_F(GP(char), p, 0x64), s); return 0; }
