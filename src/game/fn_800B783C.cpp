#include "port/types.h"
struct TypeId { S32 value, mask; };
struct Node { S32 type; };
extern "C" TypeId kClass_Enemy[];
extern "C" void CEnemy_SetState(char*, int);
static inline int IsType(Node* o, TypeId* t) { return (o->type & t->mask) == t->value; }
extern "C" int fn_800B783C(char* p, char* q)
{
    if (PORT_F(S32, p, 0x928) != 0x17 || IsType(PORT_F(GP(Node), p, 0x94c), kClass_Enemy)) {
        switch (PORT_F(S32, q, 0x824)) {
        case 1:
            if (PORT_F(S32, p, 0x824) != 0) return 0;
            PORT_F(F32, p, 0x830) = 0.0f;
            CEnemy_SetState(p, 5);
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
