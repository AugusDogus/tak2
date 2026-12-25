#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801C1E9C(void*, const char*);   // element by name
int CConsole_ExecFile(void*, const char*);     // run command file
}
// Run the command file of the element called name (or the file name itself).
extern "C" int CConsole_ExecVarFile(void* o, const char* name)
{
    char* e = fn_801C1E9C(o, name);
    const char* f = name;
    if (e) f = F(char*, e, 0x24);
    return CConsole_ExecFile(o, f);
}
