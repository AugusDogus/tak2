#include "port/types.h"
struct O {
    char pad[0x46c];
    GP(unsigned char) p0; S32 i0;
    GP(unsigned char) p1; S32 i1;
    GP(S16) p2; S32 i2;
    GP(S16) p3; S32 i3;
    GP(S32) p4; S32 i4;
    GP(S32) p5; S32 i5;
    GP(F32) p6; S32 i6;
};
extern "C" {
void fn_802C9CA4(O*, int, int);
int fn_8018F71C(const char*);   // atoi (a string; 2026-10-07)
double fn_8018F6F8(const char*);   // atof: a string (was declared int: a truncated pointer on the host; 2026-10-07)
}
extern "C" void fn_802CC0D4(O* o, int id, const char* a) {
    fn_802C9CA4(o, id, (int)PORT_ADDR(a));   // relayed as the guest address
    if (o->i0 == id) *o->p0 = fn_8018F71C(a);
    if (o->i1 == id) *o->p1 = fn_8018F71C(a);
    if (o->i2 == id) *o->p2 = fn_8018F71C(a);
    if (o->i3 == id) *o->p3 = fn_8018F71C(a);
    if (o->i4 == id) *o->p4 = fn_8018F71C(a);
    if (o->i5 == id) *o->p5 = fn_8018F71C(a);
    if (o->i6 == id) *o->p6 = fn_8018F6F8(a);
}
