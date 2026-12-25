#include "port/types.h"
extern "C" {
void Heap_DeleteArray(void*);
int strlen(const char*);
int strcpy(char*, const char*);
}
extern "C" int LoadContext__SetBasePath(GP(char)* p, const char* s)
{
    if (*p) delete[] *p;
    *p = 0;
    if (s) {
        *p = new char[strlen(s) + 2];
        if (!*p) return 0;
        strcpy(*p, s);
    }
    return 1;
}
