#include "port/types.h"
struct P8c { S32 p0; GP(void) p4; };
struct E6 { char pad[0x60]; };
struct OO { char pad[0x124]; E6 arr[6]; };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8038B490[];
extern char lbl_80384500[];
void fn_8029B3C8(void*, int);
void fn_801BBA44(void*);
void fn_801BAC74(void*);
void fn_802EA61C(void*, int);
void fn_802BD880(void*, int);
void fn_802C0BD8(void*, int);
void __builtin_delete(void*);
}
extern "C" void fn_802E08A8(char* o, int a) {
    F(char*, o, 0) = lbl_8038B490;
    if (F(void*, o, 0x8c)) fn_8029B3C8(F(void*, o, 0x8c), 0);
    if (F(void*, o, 0x90)) fn_801BBA44(F(void*, o, 0x90));
    if (F(void*, o, 0x370)) fn_801BBA44(F(void*, o, 0x370));
    if (F(P8c*, o, 0x8c)) {
        if (F(P8c*, o, 0x8c)->p4) fn_801BAC74(F(P8c*, o, 0x8c)->p4);
    }
    if (F(void*, o, 0xcc)) fn_801BAC74(F(void*, o, 0xcc));
    if (F(void*, o, 0x8c)) fn_801BAC74(F(void*, o, 0x8c));
    if (F(void*, o, 0x11c)) fn_801BAC74(F(void*, o, 0x11c));
    E6* s = &((OO*)o)->arr[0];
    char* e114 = o + 0x114;
    char* e100 = o + 0x100;
    char* ec = o + 0xec;
    char* b0 = o + 0xb0;
    char* ac = o + 0xac;
    if (s) {
        char* e = o + 0x364;
        if ((char*)s != e) {
            do {
                e = e - 0x60;
                fn_802EA61C(e + 0x30, 2);
                fn_802EA61C(e + 0x1c, 2);
            } while ((char*)s != e);
        }
    }
    fn_802EA61C(e114, 2);
    fn_802EA61C(e100, 2);
    fn_802EA61C(ec, 2);
    fn_802BD880(b0, 2);
    fn_802C0BD8(ac, 2);
    F(char*, o, 0) = lbl_80384500;
    if (a & 1) __builtin_delete(o);
}
