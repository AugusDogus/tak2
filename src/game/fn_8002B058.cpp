#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
char* fn_8021467C(void*, int);           // camera mode object by id

extern char lbl_803473AC[], lbl_803473BC[], lbl_803473CC[], lbl_803473DC[], lbl_803473E8[], lbl_803473F8[];
void fn_802AB988(void*, int, const char*, float);
void fn_802AB940(void*, int, const char*, int);
void fn_800055EC(void*, float, float);
void fn_800055D4(void*, float);
}
struct Cam { char data[0xe0]; char* Modes() { return data + 0x70; } };

// Script (player, object, offset, vel, look, height, xoff, transitions): set the object's
// camera script variables (values of -1000 are left alone) and the player camera's mode 16.
extern "C" void fn_8002B058(char* a, void* b) {
    char* p = fn_801D5FBC(a, b, 1);
    char* o = fn_801D5FBC(a, b, 0);
    float off = fn_802AB6B8(a, b);
    float vel = fn_802AB6B8(a, b);
    float look = fn_802AB6B8(a, b);
    float h = fn_802AB6B8(a, b);
    float xoff = fn_802AB6B8(a, b);
    int tr = fn_802AB650(a, b);
    if (off != -1000.0f) fn_802AB988(F(void*, o, 0x80), 3, lbl_803473AC, off);
    if (vel != -1000.0f) fn_802AB988(F(void*, o, 0x80), 3, lbl_803473BC, vel);
    if (h != -1000.0f) fn_802AB988(F(void*, o, 0x80), 3, lbl_803473CC, h);
    if (look != -1000.0f) fn_802AB988(F(void*, o, 0x80), 3, lbl_803473DC, look);
    if (xoff != -1000.0f) fn_802AB988(F(void*, o, 0x80), 3, lbl_803473E8, xoff);
    fn_802AB940(F(void*, o, 0x80), 3, lbl_803473F8, tr);
    char* m = fn_8021467C(((Cam*)lbl_8040572C)[F(int, p, 0x60fc)].Modes(), 0x10);
    fn_800055EC(m, off, look);
    fn_800055D4(m, h);
}
