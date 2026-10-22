extern "C" int** fn_800863A8(void*, int);
// Type of the selected item, or 0x6a.
extern "C" int fn_8008640C(void* v)
{
    int** it = fn_800863A8(v, 1);
    int t;
    if (it) t = **it;
    else t = 0x6a;
    return t;
}
