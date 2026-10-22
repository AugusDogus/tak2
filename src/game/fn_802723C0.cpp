#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803A8CCC[];
void fn_8028430C(void); void fn_8028C644(void); void fn_802A0880(void); void fn_80273990(void);
void fn_802B77B8(void); void fn_80299100(void); void fn_80298450(void); void fn_8029A6A0(void);
void fn_8029D464(void); void fn_8029EB58(void); void fn_8028AB48(void); void fn_80287C54(void);
void fn_8028B970(void); void fn_8028BB48(void); void fn_8028BE44(void); void fn_80272E10(void);
void fn_802B3F00(int v);
void fn_801B8824(void);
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
    fn_8029D464();
    fn_8029EB58();
    fn_8028AB48();
    fn_80287C54();
    fn_8028B970();
    fn_8028BB48();
    fn_8028BE44();
    fn_80272E10();
    fn_802B3F00(1);
    fn_801B8824();
}
