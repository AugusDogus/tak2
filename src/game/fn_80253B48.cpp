#include "port/types.h"
struct A { GP(GP(void)) p0; S32 n; };
struct Sub { char pad[8]; GP(A) a; };
struct O { char pad[4]; Sub sub; };
extern "C" {
void fn_80246874(char*, int);
void fn_8023DE2C(char*, int);
void fn_801BBA44(void*);
void __builtin_delete(void*);
}
extern "C" void fn_80253B48(char* o, int a) {
    fn_80246874(o + 0x80, 2);
    Sub* sp = (Sub*)(o + 4);
    fn_8023DE2C(o + 0x74, 2);
    fn_8023DE2C(o + 0x68, 2);
    fn_8023DE2C(o + 0x5c, 2);
    fn_8023DE2C(o + 0x50, 2);
    fn_8023DE2C(o + 0x44, 2);
    fn_8023DE2C(o + 0x38, 2);
    fn_8023DE2C(o + 0x2c, 2);
    fn_8023DE2C(o + 0x20, 2);
    fn_8023DE2C(o + 0x14, 2);
    if (sp->a) {
        int n = sp->a->n;
        for (int i = 0; i < n; i++) {
            void* e = *(GP(void)*)((long)(char*)sp->a->p0 + (i << 2));   // (long): 32-bit on the console, pointer-sized on the host (was (int): truncated the host pointer)
            if (e) fn_801BBA44(e);
        }
        A* t = sp->a;
        if (t) {
            if (t->p0) __builtin_delete(t->p0);
            __builtin_delete(t);
        }
        sp->a = 0;
    }
    if (a & 1) __builtin_delete(o);
}
