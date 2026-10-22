extern "C" {
extern int lbl_803D6C68[];
void fn_8029901C(void);
void fn_802B4108(void);
}
extern "C" void fn_802990C8(void)
{
    int saved = lbl_803D6C68[0];
    fn_8029901C();
    lbl_803D6C68[0] = saved;
    fn_802B4108();
}
