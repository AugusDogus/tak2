#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern char lbl_8034685C[];             // "%s%d"
extern char lbl_80346864[];             // missing triggerbox warning
extern GP(void) lbl_804056A0;
extern S32 lbl_80404E00;                // live group entries
char* fn_802AB73C(void*, void*, S32*);
int fn_8018E650(char*, const char*, ...);   // sprintf
char* fn_801D5A28(const char*);         // object by name
void fn_801C1AE4(void*, const char*, ...);  // warning
}

struct Group { S32 n; GP(GP(char)) items; };

// Script (basename): collect the objects basename1, basename2, ... (until one is missing) into
// a new group, marking each (+0x10c |= 0x20000); warns when there are none. Returns the group.
extern "C" void fn_8001B2AC(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    char buf[0x100];
    int n = 0;
    for (;;) {
        int k = n + 1;
        fn_8018E650(buf, lbl_8034685C, name, k);
        if (!fn_801D5A28(buf)) break;
        n = k;
    }
    if (!n) fn_801C1AE4(lbl_804056A0, lbl_80346864, a + 0xd0, name);
    Group* g = new Group;
    g->n = n;
    g->items = new char*[n];
    lbl_80404E00 += 1 + n;
    for (int i = 0; i < g->n; i++) {
        fn_8018E650(buf, lbl_8034685C, name, i + 1);
        char* o = fn_801D5A28(buf);
        g->items[i] = o;
        F(unsigned, o, 0x10c) |= 0x20000;
    }
    fn_802AB564(a, b, (int)g);
    if (own && name) delete[] name;
}
