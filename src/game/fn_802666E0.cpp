#include "port/types.h"
#include "game/vtab.h"
struct Item { S32 v; };
struct Ob { char pad[0x60]; VS8(a) virtual unsigned S8(); VS8(b) VS4(c) virtual int S21(); virtual Item* S22(int); };
struct Nd { char pad[0x64]; GP(Nd) next; };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80264304(void*);
void fn_80264E3C(void*, unsigned);
void SfxEnvPlayer__UpdateEnvironmentZones(void*, void*, unsigned);
void fn_80266CB4(void*, void*, void*, unsigned);
void EnvSoundSource__Update(Nd*, Ob*, void*, unsigned);
}
extern "C" void SfxEnvPlayer__Update(char* o)
{
    if (F(int, o, 0xac)) {
        F(int, o, 0xac) = 0;
        return;
    }
    if (F(int, o, 0x208) == 0) {
        fn_80264304(o);
        unsigned t = F(Ob*, o, 0x20)->S8();
        fn_80264E3C(o + 0xd0, t);
        if (!(t < F(unsigned, o, 0x204))) {
            F(unsigned, o, 0x204) = t + 0x64;
            if (F(Ob*, o, 0x20)->S21() == 1)
                SfxEnvPlayer__UpdateEnvironmentZones(o, (char*)F(Ob*, o, 0x20)->S22(0) + 4, t);
            int i = 0;
            char* p = o + 0x184;
            while (i < F(Ob*, o, 0x20)->S21()) {
                Ob* ob = F(Ob*, o, 0x20);
                int k = i;
                i++;
                fn_80266CB4(o, (char*)ob->S22(k) + 4, p, t);
                p += 0x1c;
            }
            Nd* n = F(Nd*, o, 0x1f4);
            while (n) {
                EnvSoundSource__Update(n, F(Ob*, o, 0x20), o, t);
                n = n->next;
            }
        }
    }
}
