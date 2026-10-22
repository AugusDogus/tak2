extern "C" {
void fn_801C1A48(void*, const char*, ...);   // message
void fn_801C1B80(void*, const char*, ...);   // info
void fn_801C1AE4(void*, const char*, ...);   // warning
int fn_80190C20(const char*, const char*);   // compare
extern char lbl_8037A6EC[], lbl_8037A700[], lbl_8037A718[], lbl_8037A730[], lbl_8037A748[],
    lbl_8037A750[], lbl_8037A758[], lbl_8037A760[], lbl_8037A768[];
}
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// "loglevel" command: report the level, or set it from one of four names.
extern "C" int fn_801C385C(char* o, const char* cmd, const char* arg)
{
    if (!arg[0]) {
        int lv = F(int, o, 4);
        if (lv == 0) fn_801C1A48(o, lbl_8037A6EC);
        else if (lv == 1) fn_801C1A48(o, lbl_8037A700);
        else if (lv == 2) fn_801C1A48(o, lbl_8037A718);
        else fn_801C1A48(o, lbl_8037A730);
    } else if (!fn_80190C20(arg, lbl_8037A748)) {
        F(int, o, 4) = 0;
        fn_801C1B80(o, lbl_8037A6EC);
    } else if (!fn_80190C20(arg, lbl_8037A750)) {
        F(int, o, 4) = 1;
        fn_801C1B80(o, lbl_8037A700);
    } else if (!fn_80190C20(arg, lbl_8037A758)) {
        F(int, o, 4) = 2;
        fn_801C1B80(o, lbl_8037A718);
    } else if (!fn_80190C20(arg, lbl_8037A760)) {
        F(int, o, 4) = 3;
        fn_801C1B80(o, lbl_8037A730);
    } else {
        fn_801C1AE4(o, lbl_8037A768, arg);
    }
    return 1;
}
