extern "C" {
extern unsigned lbl_803A93DC[];          // settings magic
int fn_802B25C8(void);
void fn_802B96B0(void);
void fn_802B39F4(void);
void fn_802B18E0(void);
void fn_802BA074(void);
void fn_802BA2C4(int);
void fn_802B96B4(void);
}
// Graphics start-up: mark the settings, initialise, then the dependent subsystems.
extern "C" int fn_802B3EA0(void)
{
    lbl_803A93DC[0] = 0x87654321;
    if (!fn_802B25C8()) return 0;
    fn_802B96B0();
    fn_802B39F4();
    fn_802B18E0();
    fn_802BA074();
    fn_802BA2C4(0);
    fn_802B96B4();
    return 1;
}
