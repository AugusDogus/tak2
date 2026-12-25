#include "port/types.h"
extern "C" {
char* ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
char* strncpy(char*, const char*, int);   // strncpy
int strlen(const char*);           // strlen
int GetPathMgr(void);
int PathManager__FindPath(int, const char*, int);
}
struct Named { S32 id; GP(char) name; };

// Script (entry): for an entry named "A<base><digits>", the entry named "B<base>" (digits
// stripped), if it exists; otherwise the entry itself.
extern "C" void GetBPathForAPath(char* a, void* b) {
    Named* e = (Named*)ts_PopInt(a, b);
    int r = 0;
    if (e->name[0] == 'A') {
        char buf[100];
        strncpy(buf, e->name, 99);
        buf[99] = 0;
        int n = strlen(buf) - 1;
        while ((unsigned char)(buf[n] - '0') <= 9) buf[n--] = 0;
        buf[0] = 'B';
        r = PathManager__FindPath(GetPathMgr(), buf, -1);
    }
    if (!r) r = (int)e;
    ts_PushInt(a, b, r);
}
