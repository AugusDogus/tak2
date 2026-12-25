#include "port/types.h"
extern "C" {
void CTextItem_SetText(char*, int);
}
extern "C" void fn_802D0730(char* p, int pa4) { CTextItem_SetText(p + 0x5c80, pa4); }
