extern "C" {
extern char lbl_803819F0[];
extern char lbl_803819F4[];
void fn_80190DEC(char*, const char*);
int fn_80190E70(const char*);
void fn_80190CB4(char*, const char*);
int fn_80190C20(const char*, const char*);
}
extern "C" void fn_8025EC9C(const char* src, const char* dir, char* out)
{
    if (!dir) {
        fn_80190DEC(out, src);
    } else {
        fn_80190DEC(out, dir);
        int n = fn_80190E70(out);
        if (n > 0 && out[n - 1] != 0x5c) fn_80190CB4(out, lbl_803819F0);
        fn_80190CB4(out, src);
    }
    int m = fn_80190E70(out) - 4;
    if (m < 0 || fn_80190C20(out + m, lbl_803819F4) != 0) fn_80190CB4(out, lbl_803819F4);
}
