#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92300000,a3=0x0 PPC_POKE=0x92000000=0x92100000,0x92000004=0x92500000,0x92100000=0x11,0x92100014=0x92110000,0x92110000=0x92300000,0x92110014=0,0x92400004=0x92500000,0x92300088=1,0x92300084=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92300000,a3=0x0 PPC_POKE=0x92000000=0x92100000,0x92000004=0x92500000,0x92100000=0x11,0x92100014=0x92110000,0x92110000=0x92300000,0x92110014=0,0x92400004=0x92500000,0x92300088=1,0x92300084=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92300000,a3=0x0 PPC_POKE=0x92000000=0x92100000,0x92000004=0x92500000,0x92100000=0x11,0x92100014=0x92110000,0x92110000=0x92300000,0x92110014=0,0x92400004=0x92500000,0x92300088=0,0x92300084=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92300000,a3=0x92400000 PPC_POKE=0x92000000=0x92100000,0x92000004=0x92500000,0x92100000=0x11,0x92100014=0x92110000,0x92110000=0x92300000,0x92110014=0,0x92400004=0x92500000,0x92300088=0,0x92300084=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92300000,a3=0x92400000 PPC_POKE=0x92000000=0x92100000,0x92000004=0x92500000,0x92100000=0x11,0x92100014=0x92110000,0x92110000=0x92300000,0x92110014=0,0x92400004=0x92600000,0x92300088=0,0x92300084=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92990000,a3=0 PPC_POKE=0x92000000=0x92100000,0x92000004=0x92500000,0x92100000=0x11,0x92100014=0x92110000,0x92110000=0x92300000,0x92110014=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92300000,a3=0 PPC_POKE=0x92000000=0
// ppcdiff-run: PPC_ARGS=a2=2
#include "game/vtab.h"
struct Nd { S32 key; char pad[0x10]; GP(Nd) next; };
struct Mg { virtual void D0(); virtual void S1(Nd*); };
struct Key { char pad[0x30]; VS6(a) virtual void S6(int); };
struct Ob { char pad[4]; GP(Mg) m; };
struct L { GP(Nd) head; GP(Mg) m; };
struct K2 : Key { char pad2[0x84 - 0x34]; S32 f84; S32 f88; };
extern "C" {
void fn_8023DEF8(void*, void*);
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
