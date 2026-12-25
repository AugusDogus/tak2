#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int VarInt__Parse(char*, const char*);   // parse integer
// Parse a 16-bit integer into the variable target: unsigned keeps the low half; signed keeps 15 bits,
// and a negative value stores the HIGH half of -(-i & 0x7fff) (0xffff), as the original does.
extern "C" int VarInt16__SetFromString(char* v, const char* s)
{
    if (F(int, v, 0) & 1) return 0;
    int i = VarInt__Parse(v, s);
    if (F(int, v, 0x40))
        *F(U16*, v, 0x48) = *(U16*)((char*)&i + 2);
    else if (i < 0)
        *F(U16*, v, 0x48) = (unsigned)-(-i & 0x7fff) >> 16;
    else
        *F(U16*, v, 0x48) = *(U16*)((char*)&i + 2) & 0x7fff;
    return 1;
}
