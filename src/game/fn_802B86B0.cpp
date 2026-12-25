#include "port/types.h"
struct N { GP(N) next; char a[0xc]; U16 h10; };
struct O { char a[0x2c]; GP(U16) p2c; char b[8]; GP(N) n38;
  N* Find(int i) { N* n;
  n = n38; while (n && n->h10 != p2c[i]) n = n->next; return n;
  } };
extern "C" void* TextureAnim__Create(O* o, N* n, int, int);
extern "C" void* fn_802B86B0(O* o, int i, int a, int b)
{
    N* n = o->Find(i);
    if (n) return TextureAnim__Create(o, n, a, b);
    return 0;
}
