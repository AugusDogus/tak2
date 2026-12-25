// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" void fn_8020069C(char*);
struct P {
    char pad[0x74]; F32 time; char p78[0x34]; GP(char) obj; S32 count;
    void Release() { if (obj) { fn_8020069C(obj); obj = 0; } }
};
extern "C" void fn_80142E74(P* p, float d)
{
    if (p->time != 0.0f) {
        p->time -= d;
        if (p->time < 0.0f) p->time = 0.0f;
    }
    if (p->count > 0) {
        p->count--;
        if (p->count == 0) p->Release();
    }
}
