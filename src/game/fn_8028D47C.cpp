#include "port/types.h"
struct A { char pad[8]; S32 key; char pad2[0xb8]; GP(A) next; };
struct Q { GP(Q) next; S32 key; };
struct Ent { GP(A) head; S32 pad[3]; };
struct Pool { S32 a[3]; };
struct List { GP(Q) head; S32 a[2]; };
struct G { char pad[0x20]; Ent a[20]; Ent b[20]; char pad2[0x450 - 0x2a0]; Pool pool; List list; char pad3[0x480 - 0x468]; S32 handles[20]; };
extern "C" {
extern G gParticleSystem;
int fn_8028D2FC(int);
void Particle__FreeEntry(void*);
void SList__Remove(void*, void*);
void SList__PushFront(void*, void*);
}
extern "C" void fn_8028D47C(int f)
{
    if (f) {
        int key = fn_8028D2FC(f);
        if (key == 0x14) return;
        A* p = gParticleSystem.a[key].head;
        while (p) {
            A* cur = p;
            p = p->next;
            if (cur->key == key) Particle__FreeEntry(cur);
        }
        p = gParticleSystem.b[key].head;
        while (p) {
            A* cur = p;
            p = p->next;
            if (cur->key == key) Particle__FreeEntry(cur);
        }
        Q* q = gParticleSystem.list.head;
        while (q) {
            Q* cur = q;
            q = q->next;
            if (cur->key == key) {
                SList__Remove(&gParticleSystem.list, cur);
                SList__PushFront(&gParticleSystem.pool, cur);
            }
        }
    } else {
        for (int i = 0; i < 20; i++) {
            if (gParticleSystem.handles[i]) fn_8028D47C(gParticleSystem.handles[i]);
        }
    }
}
