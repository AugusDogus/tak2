extern "C" {
void fn_8029F968(int);
void fn_8029F9A0(int);
void fn_8029EBE8(void);
}

extern "C" int fn_80057DDC(void) {
    fn_8029F968(1);
    fn_8029F9A0(0);
    fn_8029EBE8();
    fn_8029F9A0(1);
    fn_8029F968(0);
    return 1;
}
