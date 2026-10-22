extern "C" {
int fn_80273AA0(int, int, int);
int fn_80281E8C(int, int, int);
}
extern "C" int fn_80281E38(int a, int b, int c)
{
    int r = fn_80273AA0(a, 0, 0);
    if (r) return fn_80281E8C(r, b, c);
    return 0;
}
