#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char gAttrReader[];             // settings/ini reader
char* ts_PopString(void*, void*, S32*);
void fn_801E1DF8(void*, int, int);
void fn_801E1DFC(void*);
void AttribReader_BeginSection(void*, const char*);   // select section
char* Attr_ReadString(void*, const char*, int);  // lookup key
int strcasecmp(const char*, const char*);   // strcmp
extern char lbl_8034662C[];             // "True"
void ts_PushInt(void*, void*, int);
}

// Script (section, key): read key from section of the caller's settings (+0x1b4); returns
// 1 if it is "True".
extern "C" void Simple__GetCheckBoxSelection(char* a, void* b) {
    int own;
    char* section = ts_PopString(a, b, &own);
    char* key = ts_PopString(a, b, &own);
    fn_801E1DF8(gAttrReader, F(int, F(char*, a, 0xc8), 0x1b4), 0);
    fn_801E1DFC(gAttrReader);
    AttribReader_BeginSection(gAttrReader, section);
    char* r = Attr_ReadString(gAttrReader, key, 0);
    int v;
    if (r) v = strcasecmp(r, lbl_8034662C) == 0;
    else v = 0;
    if (own) {
        if (section) delete[] section;
        if (key) delete[] key;
    }
    ts_PushInt(a, b, v);
}
