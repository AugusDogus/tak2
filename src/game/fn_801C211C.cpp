extern "C" {
void* fn_801C4464(void*, const char*);
int VariableContext__SetScriptPath(void*, void*);
}
extern "C" int fn_801C211C(void* o, const char* name, void* v)
{
    void* p = fn_801C4464(o, name);
    if (!p) return 0;
    return VariableContext__SetScriptPath(p, v);
}
