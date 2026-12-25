#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803A8CCC[];
void fn_8028430C(void); void fn_8028C644(void); void fn_802A0880(void); void fn_80273990(void);
void fn_802B77B8(void); void fn_80299100(void); void fn_80298450(void); void fn_8029A6A0(void);
void ShadowMgr__Shutdown(void); void EffectHandle__ShutdownSystem(void); void fn_8028AB48(void); void WindMgr__Shutdown(void);
void fn_8028B970(void); void fn_8028BB48(void); void fn_8028BE44(void); void Database__Shutdown(void);
void fn_802B3F00(int v);
void App__ShutdownRuntime(void);
}
// Start-up sequence: sets the marker and initialises the subsystems in order.
extern "C" void fn_802723C0(void)
{
    lbl_803A8CCC[0] = 0x12345678;
    fn_8028430C();
    fn_8028C644();
    fn_802A0880();
    fn_80273990();
    fn_802B77B8();
    fn_80299100();
    fn_80298450();
    fn_8029A6A0();
    ShadowMgr__Shutdown();
    EffectHandle__ShutdownSystem();
    fn_8028AB48();
    WindMgr__Shutdown();
    fn_8028B970();
    fn_8028BB48();
    fn_8028BE44();
    Database__Shutdown();
    fn_802B3F00(1);
    App__ShutdownRuntime();
}
