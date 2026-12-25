#include "port/types.h"
extern "C" { char* fn_8028435C(void); int fn_80286A2C(void* a, int b, int c, void* d); int ParticleEmitter_Create(void* a, void* b, void* c, int d, int e, int f, int g, int h, int i); void fn_8028734C(void* s); }
extern "C" char* fn_80285F8C(void* a, char* b, int c, int d, float f) {
    char* s = fn_8028435C();
    if (!s) return 0;
    if (fn_80286A2C(b, c, d, s)) {
        int r = ParticleEmitter_Create(a, s + 0x10, b + 0x64, 0, 0, 0, 0, 0, -1);
        *(S32*)(s + 0x4c) = r;
        if (r) {
            *(GP(char)*)(s + 8) = b;
            *(S16*)(s + 0x38) = 2;
            *(F32*)(s + 0xc) = f;
            return *(GP(char)*)s;
        }
    }
    fn_8028734C(s);
    return 0;
}
