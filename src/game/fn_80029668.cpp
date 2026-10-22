#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, int*);
void fn_801BBA44(void*);

int fn_8018E650(char*, const char*, ...);     // sprintf
char* fn_801D5A28(const char*);               // find object by name
float fn_802ABB10(void*, int, const char*);   // get script variable (float)
void fn_802AB988(void*, int, const char*, float);
void fn_802AB940(void*, int, const char*, int);
}

// Script (name, n): if none of the switches name1..name<n> has finished (curOnTime is -1 or
// still positive), reset them all (curOnTime = onTime = -1, locked on) and push 1; else push 0.
extern "C" void fn_80029668(char* a, void* b) {
    int ok = 1;
    int own;
    char* name = fn_802AB73C(a, b, &own);
    int n = fn_802AB650(a, b);
    char buf[0x20];
    int i;
    i = 1;
    if (ok <= n) do {
        fn_8018E650(buf, "%s%d", name, i);
        float t = fn_802ABB10(F(void*, fn_801D5A28(buf), 0x80), 3, "curOnTime");
        if (t != -1.0f && !(t > 0.0f)) {
            ok = 0;
            break;
        }
    } while (++i <= n);
    if (ok) {
        for (i = 1; i <= n; i++) {
            fn_8018E650(buf, "%s%d", name, i);
            char* o = fn_801D5A28(buf);
            fn_802AB988(F(void*, o, 0x80), 3, "curOnTime", -1.0f);
            fn_802AB988(F(void*, o, 0x80), 3, "onTime", -1.0f);
            fn_802AB940(F(void*, o, 0x80), 3, "bIsLockedOn", 1);
        }
    }
    if (own && name) delete[] name;
    fn_802AB564(a, b, ok);
}
