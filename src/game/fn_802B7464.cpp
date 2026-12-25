#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xe]; U16 he; char b[8]; F32 f18, f1c, f20, f24, f28, f2c; };
extern "C" { extern F32 lbl_8038489C[]; }
extern "C" void TextureAnim__RefreshUvFlag(O* o)
{
    float k = lbl_8038489C[0];
    if (o->f18 != k || o->f1c != k || o->f20 != k || o->f24 != k || o->f28 != k || o->f2c != k)
        o->he = o->he | 1;
    else
        o->he = o->he & ~1;
}
