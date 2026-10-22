extern "C" {
extern int lbl_80405848;
extern int lbl_803DAB44[];
void fn_802BA704(void);
void fn_802B1C0C(int);
void fn_802B20BC(void);
void fn_802B1C94(void)
{
    if (lbl_80405848) {
        fn_802BA704();
        lbl_80405848 = 0;
    }
    unsigned k = lbl_803DAB44[0] - 10;
    if (k <= 1) fn_802B1C0C(0x16);
    fn_802B20BC();
}
}
