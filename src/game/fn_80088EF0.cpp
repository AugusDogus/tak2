extern "C" {
extern char lbl_803D55F4[];
extern char lbl_803D53E4[];
char* fn_801E1F28(char*);
void fn_801CBA50(char*, char*, int, int);
}
// Load the config file named by the current instance settings, if any.
extern "C" void fn_80088EF0(void)
{
    char* s = fn_801E1F28(lbl_803D55F4);
    if (s) fn_801CBA50(lbl_803D53E4, s, 0, 0);
}
