extern "C" {
extern int lbl_803D6E74[];
extern char lbl_803831D4[];
extern char lbl_80383208[];
extern char lbl_803831DC[];
extern char* gConsole;               // log
char* dblFind(const char*);          // find loaded set
char* dblFindSection(int, const char*, char*, int);   // find entry
void fn_802B7EF0(char*);
void fn_802B827C(char*);
int Database__LoadFileBuffer(const char*);            // file exists
char* fn_801B8B68(const char*);
void CmdCon__Print(char*, const char*, ...);   // message
void CmdCon__PrintNotify(char*, const char*, ...);   // warning
void Profiler_Start(int);                   // push heap
void Profiler_Stop(int);                   // pop heap
char* fn_80273FA0(const char*, int, int, int);   // load set
int Database__FinishLoadBuffer(int, int);
}
// Texture set name: the loaded one (activating its entries) or load it; 0 when the file is missing.
extern "C" char* dblLoad(const char* name, int a, int b)
{
    lbl_803D6E74[0] = 0;
    char* set = dblFind(name);
    if (set) {
        char* t = dblFindSection(0x82, lbl_803831D4, set, 0);
        if (t || (t = dblFindSection(0x86, lbl_803831D4, set, 0)) != 0) fn_802B7EF0(t);
        t = dblFindSection(0x67, lbl_803831D4, set, 0);
        if (t) fn_802B827C(t);
        return set;
    }
    if (!Database__LoadFileBuffer(name)) {
        CmdCon__PrintNotify(gConsole, lbl_803831DC, fn_801B8B68(name));
        Database__FinishLoadBuffer(1, 0);
        return 0;
    }
    CmdCon__Print(gConsole, lbl_80383208, fn_801B8B68(name));
    Profiler_Start(0x11);
    set = fn_80273FA0(name, 0, a, b);
    Profiler_Stop(0x11);
    return set;
}
