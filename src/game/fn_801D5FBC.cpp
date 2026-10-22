// ppcdiff-run: PPC_RET=fn_802AB650=0 PPC_ARGS=a3=1
// ppcdiff-run: PPC_RET=fn_802AB650=0 PPC_ARGS=a3=0
// ppcdiff-run: PPC_RET=fn_802AB650=0xffffffff
// ppcdiff-run: PPC_RET=fn_802AB650=7
// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
int fn_8020C470(void* o);
}
// Channel status: 0 stays 0 when `stop` is set; -1 (finished) triggers fn_8020C470 whose result is returned.
extern "C" int fn_801D5FBC(char* o, int ch, int stop)
{
    int r = fn_802AB650(o, ch);
    if (stop && r == 0) return 0;
    if (r == -1) return fn_8020C470(o);
    return r;
}
