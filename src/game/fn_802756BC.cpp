#include "port/types.h"
struct Chunk { U16 type, flags; S32 size; U16 x8; char name[0x36]; };
struct Loader { S32 flags; char pad04[0x14]; GP(Chunk) cur; char pad1c[0x30]; Chunk hdr; };
extern "C" {
extern Loader lbl_803D6DE0;
extern S32 lbl_80406070;                 // file is byte-swapped
void memcpy(void*, const void*, ...);
void fn_8027585C(int);                   // consume
void fn_80275914(int);
}
// The 16-bit swaps share one pair of temporaries (one pointer pair for all three).
#define SWAP16(x) (h16 = (x), p16[0] = q16[1], p16[1] = q16[0], (x) = d16)
static inline int Swap32(int v)
{
    int r;
    char* s = (char*)&v;
    char* d = (char*)&r;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    return r;
}
// Read the next chunk header (0xa..0x40 bytes by its flags) into the loader; *data = the chunk data.
extern "C" int fn_802756BC(GP(Chunk)* data)
{
    Chunk* c = lbl_803D6DE0.cur;
    if (lbl_80406070) {
        unsigned short h16;
        unsigned short d16;
        char* q16 = (char*)&h16;
        char* p16 = (char*)&d16;
        SWAP16(c->type);
        SWAP16(c->flags);
        c->size = Swap32(c->size);
        SWAP16(c->x8);
    }
    int n;
    if (c->flags & 8) n = (c->flags & 2) ? 0x40 : 0x20;
    else n = (c->flags & 2) ? 0x2a : 0xa;
    memcpy(&lbl_803D6DE0.hdr, c, n);
    if (!(lbl_803D6DE0.flags & 4) || (n & 0xa)) fn_8027585C(n);
    else fn_80275914(n);
    *data = lbl_803D6DE0.cur;
    return 1;
}
