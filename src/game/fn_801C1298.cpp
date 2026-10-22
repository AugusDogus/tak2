#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3 { F32 x, y, z; };
// Next hit of the query started by fn_801C1054: point and surface id; 0 when there are no more.
extern "C" int fn_801C1298(char* self, V3* pos, unsigned char* surf)
{
    char* n = F(char*, self, 0x804);
    if (!n) return 0;
    int i = F(int, self, 0x808);
    F(int, self, 0x808) = i + 1;
    char* arr = F(char*, n, 0x48);
    char* e;
    if (!arr || i < 0 || i >= F(int, arr, 0x18)) e = 0;
    else e = F(char*, arr, 0x20) + i * 0x14;
    if (!e) return 0;
    *pos = F(V3, e, 4);
    *surf = F(unsigned char, F(char*, e, 0), 6);
    return 1;
}
