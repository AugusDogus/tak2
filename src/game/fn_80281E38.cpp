extern "C" {
int dblLoad(int, int, int);
int AnimationTable__BindAnimation(int, int, int);
}
extern "C" int AnimationTable__Load(int a, int b, int c)
{
    int r = dblLoad(a, 0, 0);
    if (r) return AnimationTable__BindAnimation(r, b, c);
    return 0;
}
