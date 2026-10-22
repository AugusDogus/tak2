#include "port/types.h"
struct String {
    S32 cap;
    GP(char) buf;
    virtual void s0();
    virtual void Reserve(int);
};
extern "C" {
int fn_802D6350(const char*);            // length
void fn_802D6380(char*, const char*);    // strcpy
}
// String assignment.
extern "C" void fn_802D67C0(String* s, const char* t)
{
    int n = fn_802D6350(t);
    if (n > s->cap) s->Reserve(n);
    fn_802D6380(s->buf, t);
}
