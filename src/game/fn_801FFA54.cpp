#include "port/types.h"
extern "C" {
extern char lbl_8037DDF8[], lbl_8037DDD8[], lbl_8037DEA0[];
void fn_801BBA44(void* p);   // operator delete[]
void fn_80248D1C(void* m, int flags);
void fn_80201F68(void* o, int flags);
}
struct Ch { char d[0x14]; virtual void Free(int flags); };   // vptr at +0x14, slot 0
// Destructor: restores the tables, frees the array at +0x5f4, releases the child at +0x638, destroys the member and the base.
extern "C" void fn_801FFA54(char* o, int flags)
{
    char* a = PORT_F(char*, o, 0x5f4);
    PORT_F(char*, o, 0x190) = lbl_8037DDF8;
    PORT_F(char*, o, 0x1ac) = lbl_8037DDD8;
    PORT_F(char*, o, 0x30) = lbl_8037DEA0;
    if (a) delete[] a;
    Ch* c = PORT_F(Ch*, o, 0x638);
    if (c) c->Free(3);
    fn_80248D1C(o + 0x40c, 2);
    fn_80201F68(o, flags);
}
