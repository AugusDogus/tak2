#include "port/types.h"
struct E { S32 a; F32 b, c; };
extern "C" { int strcasecmp(const char*, const char*); int fn_801CEB2C(void*, char*, int); int sscanf(char*, const char*, ...); }
struct S { GP(void) f; char pad[0x28]; GP(E) arr;
    int Read(const char* name, int i) {
        char buf[0x50];
        int iv;
        float fv;
        float gv;
        if (!strcasecmp(name, "collisionType")) {
            if (fn_801CEB2C(f, buf, 0x50) > 0 && sscanf(buf, "%d", &iv) == 1) { arr[i].a = iv; return 1; }
        } else if (!strcasecmp(name, "cor")) {
            if (fn_801CEB2C(f, buf, 0x50) > 0 && sscanf(buf, "%f", &fv) == 1) { arr[i].b = fv; return 1; }
        } else if (!strcasecmp(name, "cog")) {
            if (fn_801CEB2C(f, buf, 0x50) > 0 && sscanf(buf, "%f", &gv) == 1) { arr[i].c = gv; return 1; }
        }
        return 0;
    }
};
extern "C" int CollisionMaterial__Read(S* s, const char* name, int i) { return s->Read(name, i); }
