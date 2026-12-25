#include "port/types.h"
extern "C" {
extern char lbl_8037CAC4[];
extern char lbl_8037CAD8[];
int sprintf(char*, const char*, ...);   // sprintf
char* dblLoad(char* name, int a, int b);
char* dblFindSection(int kind, const char* s, char* r, int d);
}
// Looks up the named resource (name built from the argument); on success stores its data pointer in both words. Returns success.
// "Worlds\\%s\\%s.env": the argument is the world NAME string (was declared int: a truncated host pointer; 2026-10-07).
extern "C" int World__LoadEnv(char* o, const char* id)
{
    PORT_TEMP0(char, buf[0xc8]);   // passed to guest code (guest stack on the host)
    sprintf(buf, lbl_8037CAC4, id, id);
    char* r = dblLoad(buf, 0, 0);
    if (r) {
        char* d = dblFindSection(0x402, lbl_8037CAD8, r, 0) + 0x10;
        PORT_F(char*, o, 0) = d;
        PORT_F(char*, o, 4) = d;
    }
    return r != 0;
}
