extern "C" int CmdCon__AssignDirectoryString(char*, const char*, char*);
extern "C" int fn_801C20F8(char* o, const char* s)
{
    return CmdCon__AssignDirectoryString(o, s, o + 0x24);
}
