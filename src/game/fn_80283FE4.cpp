#include "port/types.h"
struct Kind { char pad[0xc8]; U8 kind; };
struct Obj { char pad[0xc4]; GP(Obj) next; GP(Obj) a; GP(Obj) b; char pad2[8]; GP(Kind) k; };
struct Bucket { S32 w0; GP(Obj) head; };
struct Table { Bucket b[32]; Bucket& operator[](int i) { return b[i]; } Bucket* At(int i) { return b + i; } };
extern "C" void fn_80283FE4(Obj* o, Table* t)
{
    unsigned k = o->k->kind;
    if (k <= 0x1f) {
        Bucket* b = (Bucket*)(k * 8 + (long)t);
        Obj* h = b->head;
        if (!h) {
            b->head = o;
        } else {
            for (; h; h = h->next) {
                if (!h->next) {
                    h->next = o;
                    break;
                }
            }
        }
    }
    if (o->a) fn_80283FE4(o->a, t);
    if (o->b) fn_80283FE4(o->b, t);
}
