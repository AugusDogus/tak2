extern "C" {
int fn_80275454(int, int);
void Profiler_Start(int);
int fn_80273FA0(int, int, int, int);
void Profiler_Stop(int);
}
extern "C" int Database__LoadFromMemory(int a, int b, int c, int d, int e, int f)
{
    fn_80275454(b, c);
    Profiler_Start(0x11);
    int r = fn_80273FA0(a, d, e, f);
    Profiler_Stop(0x11);
    return r;
}
