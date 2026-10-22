extern "C" void fn_801AB300(void*, void*, int, int, float, float, float);
extern "C" int fn_801AE2F8(char* t, int idx, int x, float a, float b, float c)
{
    fn_801AB300(t, t + 0xec + idx * 0x400, 0x100, x, a, b, c);
    return 1;
}
