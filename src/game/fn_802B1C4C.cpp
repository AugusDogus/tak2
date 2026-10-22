extern "C" {
extern int lbl_80405848;                 // done
extern int lbl_803DAB44[];
void fn_802BA700(int);                   // (the callee ignores it)
}
extern "C" void fn_802B1C4C(void)
{
    if (lbl_80405848) return;
    int m = lbl_803DAB44[0];
    if ((unsigned)(m - 10) <= 1) return;
    fn_802BA700(m);
    lbl_80405848 = 1;
}
