#include "port/types.h"
extern "C" {
extern S32 lbl_8037B2D0[];
unsigned Compress__DeflateBuffer(const unsigned char* src, unsigned char* dest, unsigned srcLen, unsigned cap);
int Hash__Buffer32(const void* p, int n, int seed);
void* memset(void*, int, unsigned);
}
// Pack src (len bytes) into out: a 0x14-byte header (magic, raw size, packed size, two checksums) followed by the compressed data. Returns the total size.
extern "C" int fn_801CF234(const unsigned char* src, int len, char* out, int cap)
{
    char* hdr = out;
    out += 0x14;
    cap -= 0x14;
    unsigned packed = Compress__DeflateBuffer(src, (unsigned char*)out, len, cap);
    memset(hdr, 0, 0x14);
    PORT_F(S32, hdr, 0) = lbl_8037B2D0[0];
    PORT_F(S32, hdr, 4) = len;
    PORT_F(S32, hdr, 0xc) = Hash__Buffer32(src, len, 0);
    PORT_F(S32, hdr, 8) = packed;
    PORT_F(S32, hdr, 0x10) = Hash__Buffer32(out, packed, 0);
    return packed + 0x14;
}
