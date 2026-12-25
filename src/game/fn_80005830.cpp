#include "port/types.h"
#include "game/alloc.h"
extern "C" {
char* ts_PopInt(void*, void*);
char* ts_PopString(void*, void*, S32*);
int strlen(const char*);                          // strlen
int strncasecmp(const char*, const char*, int);        // strncmp
void ts_PushInt(void*, void*, int);
}
// Script: result = (name of object arg0 starts with string arg1).
extern "C" void Level__IsSubStringInNamedPtName(void* a, void* b) {
    char* obj = ts_PopInt(a, b);
    int own;
    char* s = ts_PopString(a, b, &own);
    int eq = strncasecmp(obj + 0xc, s, strlen(s)) == 0;
    if (own && s) delete[] s;
    ts_PushInt(a, b, eq);
}
