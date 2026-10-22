extern "C" void fn_801C1A48(void*, const char*, ...);   // message
// "echo" command.
extern "C" int fn_801C3E68(void* o, const char* cmd, const char* text)
{
    fn_801C1A48(o, text);
    return 1;
}
