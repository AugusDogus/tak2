#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void Timer__UpdateFrameDelta(void); void fn_80284508(void); void fn_8028901C(void); void fn_802A1544(void);
void fn_8028DC5C(void); void fn_802878B4(void); void TextureMgr__UpdateAnimations(void);
}
// Shutdown sequence.
extern "C" void fn_80272438(void)
{
    Timer__UpdateFrameDelta();
    fn_80284508();
    fn_8028901C();
    fn_802A1544();
    fn_8028DC5C();
    fn_802878B4();
    TextureMgr__UpdateAnimations();
}
