// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_801B8BE8(const char*);
int Path__BuildWithExtension(char*, const char*, const char*, const char*);
}
extern "C" int SoundDriver__StreamExists(char* self, const char* name)
{
    char path[256];
    const char* dir = "stream\\";
    char* vt = PORT_F(GP(char), self, 0x60);
    Path__BuildWithExtension(path, dir, name, PORT_FNAT(const char*, (void*), vt, 0x114)(self + PORT_F(S16, vt, 0x110)));
    if (fn_801B8BE8(path) != 0)
        return 1;
    char* vt2 = PORT_F(GP(char), self, 0x60);
    Path__BuildWithExtension(path, dir, name, PORT_FNAT(const char*, (void*), vt2, 0x11c)(self + PORT_F(S16, vt2, 0x118)));
    return fn_801B8BE8(path);
}
