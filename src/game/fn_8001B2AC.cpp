#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument
extern char lbl_8034685C[];             // "%s%d"
extern char lbl_80346864[];             // missing triggerbox warning
extern GP(void) gConsole;
extern S32 lbl_80404E00;                // live group entries
char* ts_PopString(void*, void*, S32*);
int sprintf(char*, const char*, ...);   // sprintf
char* fn_801D5A28(const char*);         // object by name
void CmdCon__PrintError(void*, const char*, ...);  // warning
}

struct Group { S32 n; GP(GP(char)) items; };

// Script (basename): collect the objects basename1, basename2, ... (until one is missing) into
// a new group, marking each (+0x10c |= 0x20000); warns when there are none. Returns the group.
extern "C" void TriggerBox__CacheInstances(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    char buf[0x100];
    int n = 0;
    for (;;) {
        int k = n + 1;
        sprintf(buf, lbl_8034685C, name, k);
        if (!fn_801D5A28(buf)) break;
        n = k;
    }
    if (!n) CmdCon__PrintError(gConsole, lbl_80346864, a + 0xd0, name);
    Group* g = new Group;
    g->n = n;
    g->items = new char*[n];
    lbl_80404E00 += 1 + n;
    for (int i = 0; i < g->n; i++) {
        sprintf(buf, lbl_8034685C, name, i + 1);
        char* o = fn_801D5A28(buf);
        g->items[i] = o;
        F(unsigned, o, 0x10c) |= 0x20000;
    }
    ts_PushInt(a, b, (int)g);
    if (own && name) delete[] name;
}
