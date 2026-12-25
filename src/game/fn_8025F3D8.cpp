// ppcdiff-coverage: the uncovered instructions are the ring index wraps (the index runs 0..count-1, never outside)
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x60]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) virtual void Go(); };   // vptr at +0x60, slot 40
// Marks every entry of the ring (+0) with 1 (index wrapped into the ring size), then runs the virtual; returns 1.
static inline int Inline1(char* r) { return PORT_F(S32, r, 4); }
extern "C" int fn_8025F3D8(char* o)
{
    int i = 0;
    if (i < PORT_F(S32, PORT_F(char*, o, 0), 4)) {
        do {
            char* r = PORT_F(char*, o, 0);
            int j = i;
            
            int n = Inline1(r);
            while (j < 0) j += n;
            while (j >= n) j -= n; char* a = PORT_F(char*, r, 0); i++;
            PORT_F(S32, PORT_F(char*, a, (j << 2)), 4) = 1;
        } while (i < PORT_F(S32, PORT_F(char*, o, 0), 4));
    }
    ((Ob*)o)->Go();
    return 1;
}
