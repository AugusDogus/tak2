#include "port/types.h"
extern "C" {
void EzString__Assign(char*, int);
}
extern "C" void CTextItem_SetText(char* p, int pa4) { EzString__Assign(p + 0x1a0, pa4); }
