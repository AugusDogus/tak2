#include "port/types.h"
struct EB { virtual void d(int); };
struct E : EB { char pad[0x74]; unsigned char c; };
struct Pool { S32 head; char pad[0x10]; S32 n; };
extern "C" void LevelObjectList__PushFreeEntry(Pool* p, E* e) {
    if (e) {
        int r = 1;
        if (e->c == 0) r = 0;
        if (r) e->c = e->c - 1;
        e->d(2);
        *(S32*)e = p->head;
        p->head = (int)e;
        p->n = p->n + 1;
    }
}
