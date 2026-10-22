#include "port/types.h"
struct String { S32 cap; GP(char) buf; };
// String::Reserve(n): fresh empty buffer for n characters.
extern "C" void fn_802D6650(String* s, int n)
{
    if (s->buf) delete[] s->buf;
    s->buf = new char[n + 1];
    if (s->buf) {
        s->buf[n] = 0;
        s->buf[0] = 0;
    }
    s->cap = n;
}
