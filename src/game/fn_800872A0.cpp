#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Names { GP(char) n[4]; };
extern "C" {
extern Names lbl_80354FEC;
char* ParticleEmitter_Create(char*, char*, int, int, int, int, int, int, int);
}
// Start the pickup's idle effect (one of four by its colour 9-12), once.
extern "C" void fn_800872A0(char* o)
{
    if (F(char*, o, 0x564) == 0) {
        int k;
        switch (F(int, o, 0x4f0)) {
        case 9:
            k = 0;
            break;
        case 10:
            k = 1;
            break;
        case 11:
            k = 2;
            break;
        case 12:
            k = 3;
            break;
        }
        Names names = lbl_80354FEC;
        F(char*, o, 0x564) = ParticleEmitter_Create(names.n[k], o + 0x34, 0, 0, 0, 0, 1, 0, -1);
    }
}
