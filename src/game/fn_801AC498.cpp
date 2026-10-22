extern "C" {
extern int lbl_804055BC;
int fn_801AE7F8(void*);
}
extern "C" int fn_801AC498(char* o)
{
    if (!lbl_804055BC) {
        if (!fn_801AE7F8(o + 0x480)) return 0;
        lbl_804055BC = 1;
    }
    return 1;
}
