#include "game/alloc.h"
extern "C" {
extern char lbl_80345524[], lbl_8034555C[];
char* ts_PopString(void*, void*, int*);
int ts_PopInt(void*, void*);
int sprintf(char*, const char*, ...);     // sprintf
int strlen(const char*);                 // strlen
char* strcpy(char*, const char*);        // strcpy
char* strcat(char*, const char*);        // strcat
int strcasecmp(const char*, const char*);    // strcmp
char* MemAlloc(int, int);
void* fn_801D5A28(const char*);
void ts_PushInt(void*, void*, void*);
}
// Script: result = object named <arg0><arg1 as number> (none if arg0 is the null name).
extern "C" void Level__GetEnvActorByBaseNameAndID(void* a, void* b) {
    void* obj = 0;
    int own;
    char* name = ts_PopString(a, b, &own);
    char num[16];
    sprintf(num, lbl_80345524, ts_PopInt(a, b));
    int len = strlen(name);
    len += strlen(num);
    char* full = MemAlloc(len + 1, 8);
    strcpy(full, name);
    strcat(full, num);
    if (name && strcasecmp(name, lbl_8034555C)) obj = fn_801D5A28(full);
    if (own && name) delete[] name;
    if (full) delete[] full;
    ts_PushInt(a, b, obj);
}
