extern "C" {
char* fn_80190DEC(char* d, const char* s);
int fn_80190E70(const char* s);
char* fn_80190CB4(char* d, const char* s);
extern char lbl_80389ED8[];
}
extern "C" void fn_802FF584(char* a, char* b, char* c) {
    fn_80190DEC(c, a);
    int n = fn_80190E70(c);
    if (n > 0 && c[n - 1] != 0x5c) fn_80190CB4(c, lbl_80389ED8);
    fn_80190CB4(c, b);
}
