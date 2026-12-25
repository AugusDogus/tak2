#include "port/types.h"
#include "game/vtab.h"
extern "C" void AxStream__ReadChunk(void* o, int a);
struct PB { char d[0x28]; VS1(f0) virtual void s1(); };
struct P : PB { char pad[0xa8 - 0x2c]; S32 ca8; char pad2[0x138 - 0xac]; S32 c138; char pad3[0x1c8 - 0x13c]; S32 c1c8, c1cc; };
struct Q { char pad[0x78]; S32 c78, c7c, c80, c84, c88; };
struct O { S32 pad; GP(Q) q; };
extern "C" void AxStream__OnUploadComplete(O* o) {
    Q* q = o->q;
    P* p = *(GP(P)*)((char*)q + 0x8c);
    if (q->c78 == 0) q->c78 = 1;
    if (p->c1c8 == 0) {
        int f = 0;
        if (p->ca8) { if (p->c138) f = 1; }
        p->c1c8 = f;
        if (f) { if (p->c1cc) p->s1(); }
    }
    if (q->c80) q->c84 = 1;
    AxStream__ReadChunk(q, 0x4000);
    q->c88 = 0;
}
