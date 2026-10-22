#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct E { char pad[0x10]; S32 i10; char pad2[8]; S32 i1c; char pad3[4]; S32 i24; char pad4[8]; S32 i30; char pad5[0x60 - 0x34]; };
extern "C" {
extern char lbl_8038B490[];
extern F32 lbl_8038A01C[];
void fn_802C0BCC(char*);
void fn_802BD850(char*);
void fn_802BD944(char*, int);
void* memset(void*, int, unsigned);
}
extern "C" char* fn_802E0784(char* o) {
    F(char*, o, 0) = lbl_8038B490;
    fn_802C0BCC(o + 0xac);
    fn_802BD850(o + 0xb0);
    int z = 0;
    F(int, o, 0x108) = z;
    F(int, o, 0xec) = z;
    int zz = 0;
    F(int, o, 0xe0) = z;
    F(int, o, 0x100) = z;
    F(int, o, 0xf4) = z;
    F(int, o, 0x114) = z;
    E* e = (E*)(o + 0x124);
    for (int i = 6; i; i--) {
        e->i1c = zz;
        e->i10 = zz;
        e->i30 = zz;
        e->i24 = zz;
        e++;
    }
    float k = lbl_8038A01C[0];
    F(int, o, 0x36c) = 0;
    char* base = o + 0xb0;
    char* p = o + 0x124;
    F(float, o, 0x398) = k;
    int n = 6;
    F(int, o, 0x90) = 0;
    F(int, o, 0x8c) = 0;
    F(int, o, 0xcc) = 0;
    F(int, o, 0x11c) = 0;
    F(int, o, 0x120) = 0;
    F(float, o, 0xd4) = k;
    F(float, o, 0xd8) = k;
    F(float, o, 0xdc) = k;
    F(int, o, 0x370) = 0;
    F(int, o, 0xd0) = 0;
    F(int, o, 0x368) = 0;
    F(int, o, 0x364) = 0;
    F(float, o, 0x3a0) = k;
    F(float, o, 0x39c) = k;
    do {
        memset(p, 0, 0x60);
        p += 0x60;
    } while (--n);
    F(int, o, 0x374) = n;
    fn_802BD944(base, 0);
    F(int, o, 0x3ac) = n;
    F(int, o, 0x40) = -1;
    F(int, o, 0x394) = n;
    F(int, o, 0x44) = n;
    return o;
}
