#include "port/types.h"
struct Stage { char d[0xe8]; };
struct Config {
    char pad0[0x68];
    S32 rgba[4];
    char pad78[0x158 - 0x78];
    char env[0x1d8 - 0x158];
    Stage stages[6];
    S32 count;
};
struct Layer { S32 v[13]; Layer() {} };
extern "C" {
int Color__PackFromInt4(U8* d, void* a, S32* rgba, ...)  /* packs four S32 channels into RGBA8 */;
int fn_802DF580(void* a, Stage* p, Layer* out);
int fn_802E0A08(void* a, U8* b, char* c, int d, Layer* e);
}
extern "C" int fn_802DF2E0(void* a, void* b, Config* o) {
    U8 color[4];
    Color__PackFromInt4(color, a, o->rgba);
    Layer arr[6];
    int n = 0;
    for (int i = 0; i < 6; i++) {
        if (fn_802DF580(a, &o->stages[i], &arr[n])) n++;
    }
    o->count = n;
    if (!n || !o->env[0]) return fn_802E0A08(b, color, 0, 0, 0);
    return fn_802E0A08(b, color, o->env, n, arr);
}
