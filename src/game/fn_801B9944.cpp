extern "C" { extern int lbl_80405628; extern char lbl_803A6960[]; char* fn_80190DEC(char*, const char*); void fn_801B9734(const char*, char*, const char*, const char*); }
extern "C" void fn_801B9944(const char* path, char* dst, int flag) {
    if (!lbl_80405628) {
        fn_80190DEC(dst, path);
    } else {
        const char* name;
        if (flag) name = "DATA_GCN\\";
        else name = "DATA\\";
        fn_801B9734(path, dst, name, lbl_803A6960);
    }
}
