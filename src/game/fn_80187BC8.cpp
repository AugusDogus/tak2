#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
// Assignment of a 0x154-byte settings record (compiler-generated operator=): header words +0..+0x38, a float
// +0x3c, two 16-byte values +0x40/+0x50, four 0x20-byte entries +0x60, four 8-byte entries +0xe0, two 8-byte
// values +0x100/+0x108, a 4x4 float matrix +0x110 and a final word +0x150. Returns the destination.
extern "C" char* fn_80187BC8(char* d, char* s)
{
    int i;
    for (i = 0; i < 0x3c; i += 4) F(U32, d, i) = F(U32, s, i);
    F(F32, d, 0x3c) = F(F32, s, 0x3c);
    for (i = 0x40; i < 0x110; i += 4) F(U32, d, i) = F(U32, s, i);
    for (i = 0x110; i < 0x150; i += 4) F(F32, d, i) = F(F32, s, i);
    F(U32, d, 0x150) = F(U32, s, 0x150);
    return d;
}
