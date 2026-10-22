extern "C" {
void* fn_801C0F24(void*);
void fn_80264964(void*, void*, float, float);
}
// Set parameter h's pair (x, y) on its program.
extern "C" int fn_801C0E08(void* h, float x, float y)
{
    void* p = fn_801C0F24(h);
    if (!p) return 0;
    fn_80264964(p, h, x, y);
    return 1;
}
