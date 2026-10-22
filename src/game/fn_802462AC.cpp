#include "port/types.h"
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
typedef void (*Cb)(int, char*);
struct Ch { char pad[0x30]; VS8(a) VS8(b) VS8(d) VS8(e) VS8(f) VS3(c) virtual void S19(int); };
extern "C" {
extern char lbl_80381240[];
void fn_8023E514(void*, int);
}
extern "C" void fn_802462AC(char* o, int flag)
{
    F(char*, o, 0x18) = lbl_80381240;
    Cb cb = F(Cb, o, 0x4c);
    if (cb)
        cb(F(int, o, 0x50), o);
    if (F(char*, o, 0x58))
        F(int, F(char*, F(char*, o, 0x58), 0x184), 0x5c) = F(int, o, 0x5c);
    else if (F(char*, o, 0x54))
        F(int, F(char*, F(char*, o, 0x54), 0x184), 0x60) = F(int, o, 0x5c);
    if (F(char*, o, 0x5c))
        F(int, F(char*, F(char*, o, 0x5c), 0x184), 0x58) = F(int, o, 0x58);
    if (F(int, o, 0x60)) {
        int z = 0;
        do {
            char* c = F(char*, F(char*, o, 0x60), 0x184);
            F(int, o, 0x60) = F(int, c, 0x5c);
            F(int, c, 0x58) = z;
            F(int, c, 0x5c) = z;
            F(int, c, 0x54) = z;
        } while (F(int, o, 0x60));
    }
    if (F(char*, o, 0x20))
        F(int, F(char*, F(char*, o, 0x20), 0x184), 0x24) = F(int, o, 0x24);
    else if (F(char*, o, 0x1c))
        F(int, F(char*, F(char*, o, 0x1c), 0x184), 0x28) = F(int, o, 0x24);
    if (F(char*, o, 0x24))
        F(int, F(char*, F(char*, o, 0x24), 0x184), 0x20) = F(int, o, 0x20);
    if (F(int, o, 0x28)) {
        int z = 0;
        do {
            ((Ch*)F(char*, o, 0x28))->S19(F(int, o, 0x1c));
            char* d = F(char*, F(char*, o, 0x28), 0x184);
            F(int, o, 0x28) = F(int, d, 0x24);
            F(int, d, 0x20) = z;
            F(int, d, 0x24) = z;
            F(int, d, 0x1c) = z;
        } while (F(int, o, 0x28));
    }
    fn_8023E514(o, flag);
}
