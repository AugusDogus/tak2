#include "port/types.h"
#include "game/vtab.h"
struct N {
    char d[0x10];
    VS8(f0)
    VS1(f1)
    virtual N* s9();
    VS8(f2)
    VS1(f3)
    virtual int s19();
};
extern "C" N* fn_802CC668(char* p);
extern "C" N* fn_802CF224(char* o, int id)
{
    N* n = fn_802CC668(o + 0x10000 - 0x5590);
    if (n) {
        do {
            if (n->s19() == id) return n;
            n = n->s9();
        } while (n);
    }
    return 0;
}
