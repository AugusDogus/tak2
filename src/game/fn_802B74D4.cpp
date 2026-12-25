#include "port/types.h"
#include "game/vtab.h"
struct Hd { char a[8]; S32 v8; char b[4]; U16 h10; };
struct O { char a[0xc]; U16 hc; char b[2]; GP(Hd) h; };
extern "C" { int TexBind__SetImageData(int a, void* b); }
extern "C" void TextureAnim__Apply(O* o)
{
    Hd* h = o->h;
    if (h) {
        int idx = o->hc;
        if (h->v8 != idx) {
            int off = idx * 0x48;
            off += 0x18;
            TexBind__SetImageData(h->h10, (char*)h + off);
            o->h->v8 = o->hc;
        }
    }
}
