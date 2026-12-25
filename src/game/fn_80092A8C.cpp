#include "port/types.h"
#include "game/alloc.h"
extern "C" {
extern char lbl_80369E98[], lbl_80369E78[], lbl_80369DA8[], CFighter__vtable[];   // vtables
extern char kClass_Fighter[];              // class id
int fn_801E43F0(void*, char*);           // base constructor
int fn_80086240(char*, int);             // inventory constructor
}
struct Array {
    GP(S32) data;
    S32 count, cap, grow, clearOnFree, f14;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Array(int n)
    {
        data = PORT_NEW_ARR(S32, n);
        count = 0;
        cap = n;
        grow = n;
        clearOnFree = 0;
        f14 = 0;
    }
};
struct ArrayRef {
    GP(Array) r;
    S32 owns;
    void Init(int n, int own = 0)
    {
        r = new Array(n);
        owns = own;
    }
};
struct Actor {
    char p0[0x5cc];
    char inv[0x7a4 - 0x5cc];
    ArrayRef parts;    // 0x7a4
    S32 handle;        // 0x7ac
    char p7b0[0x10];
    S32 f7c0, f7c4;
};
// Constructor of the big actor class.
extern "C" Actor* CFighter__ctor(Actor* p)
{
    fn_801E43F0(p, kClass_Fighter);
    PORT_F(GP(char), p, 0x190) = lbl_80369E98;
    PORT_F(GP(char), p, 0x1ac) = lbl_80369E78;
    PORT_F(GP(char), p, 0x4ac) = lbl_80369DA8;
    PORT_F(GP(char), p, 0x30) = CFighter__vtable;
    fn_80086240(p->inv, 0);
    p->parts.Init(8);
    p->f7c0 = 3;
    p->f7c4 = 0;
    p->handle = 0;
    return p;
}
