#include "port/types.h"
extern "C" {
extern char lbl_803849BC[];              // log format
extern char lbl_803DA513[];              // 32-byte aligned scratch texture (address + 31 of its buffer)
void DebugPrintf(const char*, ...);      // log
unsigned short fn_802BEF4C(void);        // allocate texture id
void memset(void*, int, int);
void fn_802BF9BC(unsigned short, int, int, int, char*);
}
// Create the 4x4 white default texture for the manager (id at +4).
extern "C" void TexBind__CreateWhite(char* m)
{
    DebugPrintf(lbl_803849BC, 4, 4);
    *(U16*)(m + 4) = fn_802BEF4C();
    char* buf = (char*)((unsigned)lbl_803DA513 & ~0x1f);
    memset(buf, 0xff, 0x40);
    fn_802BF9BC(*(U16*)(m + 4), 4, 4, 4, buf);
}
