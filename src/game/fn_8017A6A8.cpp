// ppcdiff-run: --sane PPC_ARGS=a3=1
// ppcdiff-run: --sane PPC_ARGS=a3=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
int fn_8017A6A0(void*);               // record size (68) of this class, takes the object
}
struct Rec16 { S32 a, b, c, d; };   // a 16-byte record copied word by word
// Saved record of a tracked object: position/velocity pair, a 16-byte word block, a word and the +0x168 block.
struct Saved {
    Vec3f pos, vel;      // 0x00
    Rec16 blk;           // 0x18
    S32 w;               // 0x28
    Vec3f q;             // 0x2c
    S32 a, b, c;         // 0x38
};
// Save (dir != 0) or load the tracked object's state through a Saved record.
extern "C" void fn_8017A6A8(char* o, Saved* s, S32 dir)
{
    fn_8017A6A0(o);
    if (dir) {
        s->pos.x = F(F32, o, 8); s->pos.y = F(F32, o, 0xc); s->pos.z = F(F32, o, 0x10);
        s->vel.x = F(F32, o, 0x14); s->vel.y = F(F32, o, 0x18); s->vel.z = F(F32, o, 0x1c);
        s->blk = F(Rec16, o, 0x38);
        s->w = F(S32, o, 0x4c);
        s->q.x = F(F32, o, 0x168); s->q.y = F(F32, o, 0x16c); s->q.z = F(F32, o, 0x170);
        s->a = F(S32, o, 0x174);
        s->b = F(S32, o, 0x178);
        s->c = F(S32, o, 0x17c);
    } else {
        F(F32, o, 8) = s->pos.x; F(F32, o, 0xc) = s->pos.y; F(F32, o, 0x10) = s->pos.z;
        F(F32, o, 0x14) = s->vel.x; F(F32, o, 0x18) = s->vel.y; F(F32, o, 0x1c) = s->vel.z;
        F(Rec16, o, 0x38) = s->blk;
        F(S32, o, 0x4c) = s->w;
        F(F32, o, 0x168) = s->q.x; F(F32, o, 0x16c) = s->q.y; F(F32, o, 0x170) = s->q.z;
        F(S32, o, 0x174) = s->a;
        F(S32, o, 0x178) = s->b;
        F(S32, o, 0x17c) = s->c;
    }
}
