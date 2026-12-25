#include "port/types.h"
#include "game/vtab.h"
struct Nd { S32 key; char pad[0x10]; GP(Nd) next; };
struct Mg { virtual void D0(); virtual void S1(Nd*); };
struct Key { char pad[0x30]; VS6(a) virtual void S6(int); };
struct Ob { char pad[4]; GP(Mg) m; };
struct L { GP(Nd) head; GP(Mg) m; };
struct K2 : Key { char pad2[0x84 - 0x34]; S32 f84; S32 f88; };
extern "C" {
int fn_8023DEF8(void*, void*);
void fn_8023E5B8(void*, void*, int);
}
extern "C" int fn_8023E000(L* l, K2* key, Ob* obj)
{
    Nd* n = l->head;
    while (n) {
        if ((int)key == n->key) {
            if (obj == 0) {
                l->m->S1(n);
                int b = 0;
                if (key->f88)
                    b = key->f84 == 0;
                if (b && key)
                    key->S6(3);
            } else {
                Mg* m = l->m;
                if (obj->m != m) {
                    m->S1(n);
                    fn_8023DEF8(obj, key);
                } else
                    fn_8023E5B8(n, obj, 0);   // the node (r3 still holds n), not the list
            }
            return 1;
        }
        n = n->next;
    }
    return 0;
}
