#include "port/types.h"
struct TypeId { S32 value, mask; };
struct Node { S32 type; };
extern "C" TypeId lbl_803C5E8C[];
extern "C" void fn_800B65C8(char*, int);
static inline int IsType(Node* o, TypeId* t) { return (o->type & t->mask) == t->value; }
extern "C" int fn_800B783C(char* p, char* q)
{
    if (PORT_F(S32, p, 0x928) != 0x17 || IsType(PORT_F(GP(Node), p, 0x94c), lbl_803C5E8C)) {
        switch (PORT_F(S32, q, 0x824)) {
        case 1:
            if (PORT_F(S32, p, 0x824) != 0) return 0;
            PORT_F(F32, p, 0x830) = 0.0f;
            fn_800B65C8(p, 5);
            return 1;
        case 6:
        case 7:
            break;
        default:
            goto no;
        }
    }
    return 1;
no:
    return 0;
}
// ppcdiff-run: PPC_POKE=a1+0x928=0,a2+0x824=1,a1+0x824=0
// ppcdiff-run: PPC_POKE=a1+0x928=0,a2+0x824=1,a1+0x824=1
// ppcdiff-run: PPC_POKE=a1+0x928=0,a2+0x824=6
// ppcdiff-run: PPC_POKE=a1+0x928=0,a2+0x824=8
// ppcdiff-run: PPC_POKE=a1+0x928=0x17
