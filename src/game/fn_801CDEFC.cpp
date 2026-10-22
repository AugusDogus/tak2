extern "C" int fn_801CDE94(void*, int);
extern "C" int fn_801CDEFC(void* r, int a, int b)
{
    if (a <= b) return a + fn_801CDE94(r, b - a);
    return b + fn_801CDE94(r, a - b);
}
