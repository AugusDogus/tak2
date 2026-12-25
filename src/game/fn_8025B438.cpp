// ppcdiff-run: PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_80261218(int, void*);
void fn_8026A334(void);
int fn_8025DBA8(void*, int);
int fn_80260120(void*, int);
}
extern "C" int fn_8025B438(char* self, int arg)
{
    PORT_F(S32, self, 0x180) = fn_80261218(arg, self + 0x1d8);
    if (PORT_F(S32, self, 0x180) == 0)
        return 0;
    fn_8026A334();
    fn_8025DBA8(self, PORT_F(S32, self, 0x180));
    fn_80260120(self + 0xcc, PORT_F(S32, self, 0x180));
    return 1;
}
