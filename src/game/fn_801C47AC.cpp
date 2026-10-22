#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Script variable: flags at +0, vptr at +4.
struct Var {
    S32 flags;
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5();
    virtual int Value();                   // +0x38
};
extern "C" {
extern char lbl_803D5340[];              // variable registry
void fn_801CA6EC(char*, int, int, int, int);
}
// Register the variable's value under its id (+0x38) when it has one.
extern "C" void fn_801C47AC(Var* v)
{
    int id = F(int, v, 0x38);
    if (id < 0) return;
    fn_801CA6EC(lbl_803D5340, id, v->Value(), 0, F(int, v, 0x3c));
}
