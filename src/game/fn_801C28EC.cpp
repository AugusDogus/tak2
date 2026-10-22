#include "port/types.h"
// Script variable object (flags at +0, vptr at +4).
struct Var {
    U32 flags;
    virtual ~Var();
};
extern "C" {
extern S32 lbl_804056A8;                 // archive mounted
char* fn_801C4464(void*, const char*);   // element by name
void fn_801C6548(char*, void*, const char*);
Var* fn_801C50C4(void*, int, const char*, void*, int, int, int, int);   // string variable ctor
int fn_801C6260(char*, Var*);            // add variable
}
static inline int Mounted() { return lbl_804056A8 != 0; }
// Register the string variable vname of element ename, stored at ptr.
extern "C" int fn_801C28EC(void* o, const char* ename, const char* vname, void* ptr, int def, int a, int ro,
                            int b, int c)
{
    char* e = fn_801C4464(o, ename);
    if (!e) return 0;
    fn_801C6548(e, ptr, vname);
    if (Mounted()) return 1;
    Var* v = fn_801C50C4(operator new(0x4c), a, vname, ptr, ro ^ 1, def, b, c);
    if (!v) return 0;
    if (!fn_801C6260(e, v)) {
        delete v;
        return 0;
    }
    return 1;
}
