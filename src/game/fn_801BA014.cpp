extern "C" { extern int lbl_80405F2C; int fn_801BA270(int); }
extern "C" int fn_801BA014(int arg) {
    int old = lbl_80405F2C;
    if (!arg || fn_801BA270(arg)) lbl_80405F2C = arg;
    return old;
}
