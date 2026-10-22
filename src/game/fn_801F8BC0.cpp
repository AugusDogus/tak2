#include "port/types.h"
extern "C" {
extern char lbl_803D3C58[];
extern F32 lbl_8037CDB4[];
char* fn_801B49FC(char* t);
}
// Returns twice the value (+8) of the entry found in the table, or the constant when none.
extern "C" float fn_801F8BC0(void)
{
    char* e = fn_801B49FC(lbl_803D3C58);
    if (e) { float v = PORT_F(F32, e, 8); return v + v; }
    return lbl_8037CDB4[0];
}
