#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; S32 k; char a[0x14]; F32 f20; char b[0x84]; F32 fa8; char c[0x60]; };
struct Q { GP(Ent) link; };
struct Node;
struct Item { GP(Node) head; char p[12]; };
struct S { char a[0x20]; Item h[1]; };
struct Node { char a[0x70]; GP(Ent) owner; char b[0x50]; GP(Node) next; };
extern "C" {
extern S gParticleSystem;
extern F32 lbl_80383CD8[];
void Particle__FreeEntry(void* e);
}
extern "C" void Emitter__FreeParticles(Ent* e, float f)
{
    if (f == e->fa8) return;
    Node* n = gParticleSystem.h[e->k].head;
    while (n) {
        Node* c = n;
        n = c->next;
        if (c->owner == e) Particle__FreeEntry(c);
    }
    unsigned fl = e->fl;
    float k = lbl_80383CD8[0];
    fl |= 0x800;
    e->fa8 = f;
    e->fl = fl;
    e->f20 = k;
}
