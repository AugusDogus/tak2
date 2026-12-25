extern "C" {
void CmdCon__Print(void*, const char*, ...);   // message
void CmdCon__PrintNotify(void*, const char*, ...);   // info
void CmdCon__PrintError(void*, const char*, ...);   // warning
int strcasecmp(const char*, const char*);   // compare
extern char lbl_8037A6EC[], lbl_8037A700[], lbl_8037A718[], lbl_8037A730[], lbl_8037A748[],
    lbl_8037A750[], lbl_8037A758[], lbl_8037A760[], lbl_8037A768[];
}
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// "loglevel" command: report the level, or set it from one of four names.
extern "C" int CmdCon__Verbosity(char* o, const char* cmd, const char* arg)
{
    if (!arg[0]) {
        int lv = F(int, o, 4);
        if (lv == 0) CmdCon__Print(o, lbl_8037A6EC);
        else if (lv == 1) CmdCon__Print(o, lbl_8037A700);
        else if (lv == 2) CmdCon__Print(o, lbl_8037A718);
        else CmdCon__Print(o, lbl_8037A730);
    } else if (!strcasecmp(arg, lbl_8037A748)) {
        F(int, o, 4) = 0;
        CmdCon__PrintNotify(o, lbl_8037A6EC);
    } else if (!strcasecmp(arg, lbl_8037A750)) {
        F(int, o, 4) = 1;
        CmdCon__PrintNotify(o, lbl_8037A700);
    } else if (!strcasecmp(arg, lbl_8037A758)) {
        F(int, o, 4) = 2;
        CmdCon__PrintNotify(o, lbl_8037A718);
    } else if (!strcasecmp(arg, lbl_8037A760)) {
        F(int, o, 4) = 3;
        CmdCon__PrintNotify(o, lbl_8037A730);
    } else {
        CmdCon__PrintError(o, lbl_8037A768, arg);
    }
    return 1;
}
