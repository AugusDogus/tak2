#include "port/types.h"
extern "C" {
extern S32 lbl_804056F0, lbl_804056F4;
extern char lbl_803D5340[];
void fn_801CA6EC(void* t, int id, void* rec, int a, void* p);
void fn_801CA81C(void* t, int id, int a, void* o, int b);
}
struct Rec { S32 a, b; GP(char) o; S32 c, d, e, f; };
// Sends the event record (hit data) to the registry when the owner has a listener (+0xfc of the object at +0x80), then the plain notification; returns 1.
extern "C" int fn_80207C04(char* o, int a, int b, int c, int d, int e, int f)
{
    char* p = PORT_F(char*, o, 0x80);
    if (PORT_F(S32, p, 0xfc)) {
        Rec r;
        r.a = b;
        r.b = f;
        r.o = o; r.e = PORT_F(S32, p, 0x78);
        r.c = c;
        r.d = e;
        
        r.f = d;
        fn_801CA6EC(lbl_803D5340, lbl_804056F0, &r, a, o + 0x194);
    }
    fn_801CA81C(lbl_803D5340, lbl_804056F4, 0, o, a);
    return 1;
}
