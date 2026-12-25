#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int strlen(const char* s);
char* MemAlloc(int n, int a);
int strcpy(char* d, const char* s);
void ScriptPushPointer(void* o, int i, char* p, int a, int b);
void Script__PopToVariable(void* o, int i, int n);
}
extern "C" void Script__SetStringVariable(void* o, int i, int n, const char* str)
{
    char* p = MemAlloc(strlen(str) + 1, 8);
    strcpy(p, str);
    ScriptPushPointer(o, i, p, 0, 1);
    Script__PopToVariable(o, i, n);
}
