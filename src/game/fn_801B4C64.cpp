#include "port/types.h"
struct E { S32 a; F32 b, c; };
extern "C" { int sprintf(char*, const char*, ...); int strlen(char*); void TableFile__WriteToken(void*, char*, int); }
struct S { GP(void) f; char pad[0x28]; GP(E) arr;
    void Write(int i) {
        char buf[0x50];
        sprintf(buf, "collisionType %d", arr[i].a);
        TableFile__WriteToken(f, buf, strlen(buf));
        sprintf(buf, "cor %f", arr[i].b);
        TableFile__WriteToken(f, buf, strlen(buf));
        sprintf(buf, "cog %f", arr[i].c);
        TableFile__WriteToken(f, buf, strlen(buf));
    }
};
extern "C" void CollisionMaterial__Write(S* s, int i) { s->Write(i); }
