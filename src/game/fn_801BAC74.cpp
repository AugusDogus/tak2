#include "port/types.h"
extern "C" {
extern char lbl_803D49A0[]; extern S32 lbl_80405F34;
void fn_8019DD60(void*); void fn_8019DE3C(void*);
void* fn_801BA238(int, void*); void* fn_801BA58C(void*, void*, int, int);
}
extern "C" int fn_801BAC74(char* p) {
    fn_8019DD60(lbl_803D49A0);
    if (!p) { asm volatile (".long 1"); asm volatile (".long 1"); }
    int list = lbl_80405F34;
    char* q = p;
    do { q -= 4; } while (*(S32*)q == -1);
    if (!q) { asm volatile (".long 1"); asm volatile (".long 1"); }
    void* h = fn_801BA238(list, p);
    if (!h) return 0;
    void* b = fn_801BA58C(h, q, 1, 1);
    fn_8019DE3C(lbl_803D49A0);
    return b != 0;
}
