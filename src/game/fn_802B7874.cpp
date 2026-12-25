#include "port/types.h"
struct TexDesc { S32 format; GP(TexDesc) mips; S32 pad08; GP(char) data; char pad10[0xc]; GP(char) tlut; };
// Turn the file offsets of a texture (data, tlut, mip chain) into pointers from base.
extern "C" void TextureSet__RelocatePointers(TexDesc* d, char* base)
{
    if (d->data) d->data = base + (int)d->data;
    if (d->tlut) d->tlut = base + (int)d->tlut;
    if (d->mips) {
        d->mips = (TexDesc*)(base + (int)d->mips);
        TextureSet__RelocatePointers(d->mips, base);
    }
}
