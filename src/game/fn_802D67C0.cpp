#include "port/types.h"
struct String {
    S32 cap;
    GP(char) buf;
    virtual void s0();
    virtual void Reserve(int);
};
extern "C" {
int EzString__StrLen(const char*);            // length
int EzString__StrCopy(char*, const char*);    // strcpy
}
// String assignment.
extern "C" void EzString__Assign(String* s, const char* t)
{
    int n = EzString__StrLen(t);
    if (n > s->cap) s->Reserve(n);
    EzString__StrCopy(s->buf, t);
}
