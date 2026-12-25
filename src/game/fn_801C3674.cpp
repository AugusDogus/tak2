extern "C" int CConsole_ExecFile(void*, const char*);   // run command file
// "exec" command.
extern "C" int Cmd_exec(void* o, const char* cmd, const char* file)
{
    return CConsole_ExecFile(o, file);
}
