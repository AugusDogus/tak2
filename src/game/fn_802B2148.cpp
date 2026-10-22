extern "C" {
extern int lbl_80405854;                 // channel count
void fn_802B23FC(void);
void fn_802B2458(void);
}
// Reset: 8 channels, mark all slots dirty, then reset each channel.
extern "C" void fn_802B2148(void)
{
    lbl_80405854 = 8;
    fn_802B23FC();
    fn_802B2458();
}
