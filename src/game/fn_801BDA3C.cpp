extern "C" {
int RenderInstance__FreeInstanceData(void*);
void RenderInstance__ReleaseRuntimeData(void*);
}
extern "C" int fn_801BDA3C(void* p)
{
    RenderInstance__FreeInstanceData(p);
    RenderInstance__ReleaseRuntimeData(p);
    return 1;
}
