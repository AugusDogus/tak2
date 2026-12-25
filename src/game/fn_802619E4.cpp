// ppcdiff-run: PPC_RET=fn_801B8BE8=0
// ppcdiff-run: PPC_RET=fn_801B8BE8=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_801B8BE8(const char*);
int fn_801C04B8(char*, const char*, const char*, const char*);
}
extern "C" int fn_802619E4(char* self, const char* name)
{
    char path[256];
    const char* dir = "stream\\";
    char* vt = PORT_F(GP(char), self, 0x60);
    fn_801C04B8(path, dir, name, PORT_FNAT(const char*, (void*), vt, 0x114)(self + PORT_F(S16, vt, 0x110)));
    if (fn_801B8BE8(path) != 0)
        return 1;
    char* vt2 = PORT_F(GP(char), self, 0x60);
    fn_801C04B8(path, dir, name, PORT_FNAT(const char*, (void*), vt2, 0x11c)(self + PORT_F(S16, vt2, 0x118)));
    return fn_801B8BE8(path);
}
