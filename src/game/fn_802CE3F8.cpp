#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V { char pad[0x198]; virtual void D(int); };
extern "C" {
extern char lbl_80386240[];
void fn_802CEA2C(char*);
void fn_802CC374(char*, int);
void fn_802D2124(char*, int);
void fn_802D6D6C(char*, int);
void fn_802CD700(char*, int);
}
extern "C" void fn_802CE3F8(char* o, int a) {
    F(char*, o, 0x198) = lbl_80386240;
    char* b = o + 0x10000;
    fn_802CEA2C(o);
    fn_802CC374(b - 0x5590, 2);
    char* m = b - 0x60f4;
    fn_802D2124(b - 0x573c, 2);
    char* t = o + 0x5e6c;
    fn_802D2124(b - 0x58d8, 2);
    fn_802D2124(b - 0x5a84, 2);
    fn_802D2124(b - 0x5c20, 2);
    fn_802D2124(b - 0x5dbc, 2);
    fn_802D2124(b - 0x5f58, 2);
    fn_802D2124(m, 2);
    char* s = o + 0x6008;
    if (s) {
        char* e = t + 0x409c;
        if (s != e) {
            char* p = s;
            do {
                e -= 0x540;
                ((V*)e)->D(0);
            } while (p != e);
        }
    }
    fn_802D2124(t, 2);
    fn_802D6D6C(o + 0x5c80, 2);
    fn_802CD700(o, a);
}
