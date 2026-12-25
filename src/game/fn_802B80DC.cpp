#include "port/types.h"
struct TexDesc { U32 format; GP(TexDesc) mips; char pad08[0x20]; char name[0x20]; };
extern "C" {
extern U16 lbl_804058D0;      // last texture id
extern char lbl_803848AC[];              // "*** Error loading texture \"%s\": gfxTexCache fail..."
unsigned short fn_802BEF4C(void);        // allocate texture id
int fn_802BF5E4(unsigned short, int, TexDesc*, int);   // create texture (level)
int fn_802BF3FC(unsigned short, int);   // set texture flag
int fn_8018E650(char*, const char*, ...);    // sprintf
void fn_801B77D8(const char*, ...);       // printf
}
// Create the texture for d with its mip chain; its id, or the previous id on failure.
extern "C" unsigned short fn_802B80DC(void*, int, TexDesc* d)
{
    unsigned short id = fn_802BEF4C();
    if (!fn_802BF5E4(id, 0, d, 0)) {
        char buf[100];
        fn_8018E650(buf, lbl_803848AC, d->name, lbl_804058D0);
        fn_801B77D8(buf);
        return lbl_804058D0;
    }
    lbl_804058D0 = id;
    if (d->format & 0x800) fn_802BF3FC(id, 4);
    if (d->format & 0x4000) fn_802BF3FC(id, 8);
    if (d->format & 0x40) fn_802BF3FC(id, 0x10);
    int level = 1;
    for (TexDesc* m = d->mips; m; m = m->mips) fn_802BF5E4(id, level++, m, 0);
    return id;
}
