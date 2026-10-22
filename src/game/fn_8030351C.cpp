// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_POKE=a1+0x144=0x92000000,a1+0x15c=0x92100000,0x92000000=0x00000001,0x92000004=0x02ff0000,0x92000008=0x0000ff01,0x9200000c=0x02ff0000,0x92000010=0x00ff0000
// ppcdiff-run: --sane PPC_ARGS=a2=2 PPC_POKE=a1+0x144=0x92000000,a1+0x15c=0x92100000,0x9200003c=0x00000001,0x92000040=0x02ffff00,0x92000044=0x01020000,0x92000048=0x00000000,0x9200004c=0x01ff0203
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=0 PPC_POKE=a1+0x144=0x92000000,a1+0x15c=0x92100000,0x92000000=0x00000001,0x92000004=0x02ff0000,0x92000008=0x0000ff01,0x9200000c=0x02ff0000,0x92000010=0x00ff0000
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=a1+0x144=0x92000000,a1+0x15c=0x92100000,0x9200001c=0x000000ff
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_8030351C(char* o, S32 node);
struct Bone { char pad[0x60]; Vec3f v[8]; };     // 0xc0 bytes; the accumulated vectors start at +0x60
// Water mesh hierarchy pass over node (31-byte records at +0x144: children at +3..+6, a 4x4 table of partner nodes
// at +0xb, 0xff = none): recurses into each child, then for every partner b of child slot j adds the partner's
// vector j^1 into the child's vector j and copies the sum back into the partner (bones of 0xc0 bytes at +0x15c).
extern "C" void fn_8030351C(char* o, S32 node)
{
    char* rec = F(GP(char), o, 0x144) + node * 31;
    U8* kids = (U8*)(rec + 3);
    U8* tbl = (U8*)(rec + 0xb);
    for (S32 i = 0; i < 4; i++) {
        S32 child = kids[i];
        if (child == 0xff) continue;
        fn_8030351C(o, child);
        U8* g = tbl + i * 4;
        for (S32 j = 0; j < 4; j++) {
            S32 b = *g++;
            if (b == 0xff) continue;
            Bone* bones = F(GP(Bone), o, 0x15c);
            Bone* pb = (Bone*)((char*)bones + b * 0xc0);
            Bone* cb = (Bone*)((char*)bones + kids[i] * 0xc0);
            cb->v[j] += pb->v[j ^ 1];
            pb->v[j ^ 1] = cb->v[j];
        }
    }
}
