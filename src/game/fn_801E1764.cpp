#include "port/types.h"
extern "C" {
int ScriptTopType(void* o, int ch);
char* ts_PopInt(void* o, int ch);
char* ts_PopString(void* o, int ch, S32* own);
void ts_PushInt(void* o, int ch, int v);
int strcasecmp(const char* a, const char* b);   // strcmp
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Pushes strcmp of the two string arguments, 1 when one is missing.
extern "C" void String__CompareNoCase(char* o, int ch)
{
    char* s1 = 0;
    int own1 = 0;
    switch (ScriptTopType(o, ch)) {
    case 1:
        s1 = ts_PopInt(o, ch);
        break;
    case 3:
    case 4:
    case 5:
        s1 = ts_PopString(o, ch, &own1);
        break;
    }
    char* s2 = 0;
    int own2 = 0;
    switch (ScriptTopType(o, ch)) {
    case 1:
        s2 = ts_PopInt(o, ch);
        break;
    case 3:
    case 4:
    case 5:
        s2 = ts_PopString(o, ch, &own2);
        break;
    }
    if (!s2 || !s1)
        ts_PushInt(o, ch, 1);
    else
        ts_PushInt(o, ch, strcasecmp(s2, s1));
    if (own2 && s2) Heap_DeleteArray(s2);
    if (own1 && s1) Heap_DeleteArray(s1);
}
