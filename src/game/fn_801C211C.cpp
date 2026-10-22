extern "C" {
void* fn_801C4464(void*, const char*);
int fn_801C61D0(void*, void*);
}
extern "C" int fn_801C211C(void* o, const char* name, void* v)
{
    void* p = fn_801C4464(o, name);
    if (!p) return 0;
    return fn_801C61D0(p, v);
}
