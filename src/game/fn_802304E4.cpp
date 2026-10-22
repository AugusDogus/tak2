#include "port/types.h"
extern "C" {
extern char lbl_8037F724[];
char* fn_80274F60(int kind, const char* s, char* r, S32* size);
void* fn_801BB8D8(unsigned n);   // operator new
char* fn_802306E0(void* mem, int a, char* r, char* p);
}
static inline unsigned Bswap(unsigned v)
{
    unsigned a;
    unsigned r;
    unsigned char* pa = (unsigned char*)&a;
    unsigned char* pr = (unsigned char*)&r;
    a = v;
    pr[0] = pa[3];
    pr[1] = pa[2];
    pr[2] = pa[1];
    pr[3] = pa[0];
    return r;
}
// Loads the named resource, byte-swaps its header and 32 size words and builds the slot object from it.
extern "C" char* fn_802304E4(char* name, int a)
{
    int size;
    char* r = fn_80274F60(0x281, lbl_8037F724, name, &size);
    if (!r || !size) return 0;
    char* tab = r + 0xa0;
    PORT_F(U32, r, 0) = Bswap(PORT_F(U32, r, 0));
    U32* q = (U32*)(r + 4);
    for (int i = 0; i < 32; i++) {
        *q = Bswap(*q);
        q++;
    }
    return fn_802306E0(fn_801BB8D8(0x110), a, r, tab);
}
