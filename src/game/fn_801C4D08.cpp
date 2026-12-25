// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
struct IntVar { char pad0[0x40]; S32 isUnsigned, hex; };
static inline void DivBy(unsigned& v, unsigned b) { v /= b; }
// Format an integer for the variable (signed unless +0x40, 0x-prefixed hex when +0x44) into buf
// of size bytes; an empty string when it does not fit.
extern "C" void fn_801C4D08(IntVar* v, unsigned val, char* buf, int size)
{
    if (!buf) return;
    if (size <= 0) return;
    if (size == 1) {
        buf[0] = 0;
        return;
    }
    int i = 0;
    if (!v->isUnsigned && (int)val < 0) {
        buf[0] = '-';
        i = 1;
        val = -val;
    }
    unsigned base = 10;
    if (v->hex) {
        if (i + 2 >= size) {
            buf[0] = 0;
            return;
        }
        buf[i++] = '0';
        buf[i++] = 'x';
        base = 16;
    }
    i++;
    for (unsigned t = val; t >= base; t /= base) i++;
    if (size <= i) {
        buf[0] = 0;
        return;
    }
    buf[i] = 0;
    i--;
    do {
        unsigned d = val % base;
        if (d <= 9) buf[i--] = d + '0';
        else buf[i--] = d + 'a' - 10;
        DivBy(val, base);
    } while (val);
}
