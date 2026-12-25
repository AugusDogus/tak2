extern "C" { void fn_802DE2D8(void* a, int c, int d); void fn_802DEEA4(void* a, int b, int c, char* buf); int fn_801C211C(int g, int c, char* buf); int CConsole_ExecVarFile(int g, int c); int fn_801C1D78(int g, int c); extern int gConsole; }
extern "C" int fn_802DDA0C(void* a, int b, int c, int d) {
    char buf[0x100];
    fn_802DE2D8(a, c, d);
    fn_802DEEA4(a, b, c, buf);
    fn_801C211C(gConsole, c, buf);
    int r = CConsole_ExecVarFile(gConsole, c);
    fn_801C1D78(gConsole, c);
    return r;
}
