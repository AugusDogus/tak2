#include "game/alloc.h"
extern "C" {
extern char lbl_80345524[], lbl_8034555C[];
char* fn_802AB73C(void*, void*, int*);
int fn_802AB650(void*, void*);
int fn_8018E650(char*, const char*, ...);     // sprintf
int fn_80190E70(const char*);                 // strlen
char* fn_80190DEC(char*, const char*);        // strcpy
char* fn_80190CB4(char*, const char*);        // strcat
int fn_80190C20(const char*, const char*);    // strcmp
char* fn_801BA0CC(int, int);
void* fn_801D5A28(const char*);
void fn_802AB564(void*, void*, void*);
}
// Script: result = object named <arg0><arg1 as number> (none if arg0 is the null name).
extern "C" void fn_80005D8C(void* a, void* b) {
    void* obj = 0;
    int own;
    char* name = fn_802AB73C(a, b, &own);
    char num[16];
    fn_8018E650(num, lbl_80345524, fn_802AB650(a, b));
    int len = fn_80190E70(name);
    len += fn_80190E70(num);
    char* full = fn_801BA0CC(len + 1, 8);
    fn_80190DEC(full, name);
    fn_80190CB4(full, num);
    if (name && fn_80190C20(name, lbl_8034555C)) obj = fn_801D5A28(full);
    if (own && name) delete[] name;
    if (full) delete[] full;
    fn_802AB564(a, b, obj);
}
