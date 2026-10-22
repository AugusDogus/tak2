#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_801BC750(void); void fn_80284508(void); void fn_8028901C(void); void fn_802A1544(void);
void fn_8028DC5C(void); void fn_802878B4(void); void fn_802B7800(void);
}
// Shutdown sequence.
extern "C" void fn_80272438(void)
{
    fn_801BC750();
    fn_80284508();
    fn_8028901C();
    fn_802A1544();
    fn_8028DC5C();
    fn_802878B4();
    fn_802B7800();
}
