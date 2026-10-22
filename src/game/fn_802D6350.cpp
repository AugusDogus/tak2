// strlen, 0 for a null string.
extern "C" int fn_802D6350(const char* s)
{
    int n = 0;
    if (s) while (s[n]) n++;
    return n;
}
