extern "C" void CmdCon__Print(void*, const char*, ...);   // message
// "echo" command.
extern "C" int Cmd_echo(void* o, const char* cmd, const char* text)
{
    CmdCon__Print(o, text);
    return 1;
}
