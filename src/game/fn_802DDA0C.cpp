extern "C" { void fn_802DE2D8(void* a, int c, int d); void fn_802DEEA4(void* a, int b, int c, char* buf); void fn_801C211C(int g, int c, char* buf); int fn_801C239C(int g, int c); void fn_801C1D78(int g, int c); extern int lbl_804056A0; }
extern "C" int fn_802DDA0C(void* a, int b, int c, int d) {
    char buf[0x100];
    fn_802DE2D8(a, c, d);
    fn_802DEEA4(a, b, c, buf);
    fn_801C211C(lbl_804056A0, c, buf);
    int r = fn_801C239C(lbl_804056A0, c);
    fn_801C1D78(lbl_804056A0, c);
    return r;
}
