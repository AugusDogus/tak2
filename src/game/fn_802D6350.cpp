// strlen, 0 for a null string.
extern "C" int EzString__StrLen(const char* s)
{
    int n = 0;
    if (s) while (s[n]) n++;
    return n;
}
