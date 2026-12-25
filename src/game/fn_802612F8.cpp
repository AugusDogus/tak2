#include "port/types.h"
struct Q { S32 a, b, c, d; };
struct Obj { char pad[0x4]; S32 i4; S32 i8; char pad2[0x60 - 0xc]; GP(char) vt; S32 i64; char pad3[0x384 - 0x68]; S32 i384; char pad4[0x4dc - 0x388]; Q q[3]; };
extern "C" {
extern char lbl_80382740[];
int SoundDriver__ConstructBase(void*);
int fn_8026181C(void*);
}
extern "C" Obj* fn_802612F8(Obj* o)
{
    SoundDriver__ConstructBase(o);
    o->vt = lbl_80382740;
    {
        Q* q = &o->q[0];
        q->b = 0;
        q->a = 0;
        q->c = 0;
        q->d = 0;
    }
    {
        Q* q = &o->q[1];
        q->b = 0;
        q->a = 0;
        q->c = 0;
        q->d = 0;
    }
    {
        Q* q = &o->q[2];
        q->b = 0;
        q->a = 0;
        q->c = 0;
        q->d = 0;
    }
    o->i64 = 0;
    o->i384 = 0;
    o->i8 = fn_8026181C(o);
    return o;
}
