extern "C" {
extern unsigned lbl_803A93DC[];          // settings magic
int gfxInitVideo(void);
void fn_802B96B0(void);
void fn_802B39F4(void);
void fn_802B18E0(void);
void fn_802BA074(void);
void fn_802BA2C4(int);
void MatrixStack__LoadIdentity(void);
}
// Graphics start-up: mark the settings, initialise, then the dependent subsystems.
extern "C" int Gfx__Initialize(void)
{
    lbl_803A93DC[0] = 0x87654321;
    if (!gfxInitVideo()) return 0;
    fn_802B96B0();
    fn_802B39F4();
    fn_802B18E0();
    fn_802BA074();
    fn_802BA2C4(0);
    MatrixStack__LoadIdentity();
    return 1;
}
