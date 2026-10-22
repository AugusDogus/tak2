extern "C" {
int fn_80275454(int, int);
void fn_801BCD70(int);
int fn_80273FA0(int, int, int, int);
void fn_801BCE44(int);
}
extern "C" int fn_80273BEC(int a, int b, int c, int d, int e, int f)
{
    fn_80275454(b, c);
    fn_801BCD70(0x11);
    int r = fn_80273FA0(a, d, e, f);
    fn_801BCE44(0x11);
    return r;
}
