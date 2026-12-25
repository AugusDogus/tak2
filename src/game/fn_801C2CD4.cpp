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
int fn_801C6260(char*, Var*);            // add variable
Var* VarRealUnit__Init(void*, int, const char*, void*, const char*, void*, void*, int, int);
}
static inline int Mounted() { return lbl_804056A8 != 0; }
// Register a float variable with converter functions and a unit label.
extern "C" int VarRealUnit__Create(void* o, const char* ename, const char* vname, void* ptr, const char* unit,
                           void* get, void* set, int a, int b, int c)
{
    char* e = fn_801C4464(o, ename);
    if (!e) return 0;
    fn_801C6548(e, ptr, vname);
    if (Mounted()) return 1;
    Var* v = VarRealUnit__Init(operator new(0x58), a, vname, ptr, unit, get, set, b, c);
    if (!v) return 0;
    if (!fn_801C6260(e, v)) {
        delete v;
        return 0;
    }
    return 1;
}
