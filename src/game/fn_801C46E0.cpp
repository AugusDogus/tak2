extern "C" int fn_80190E70(const char*);   // strlen
// Does s contain a '\\' before its last character?
extern "C" int fn_801C46E0(const char* s)
{
    int n = fn_80190E70(s) - 1;
    if (n <= 0) return 0;
    for (int i = 0; i < n; i++)
        if (s[i] == '\\') return 1;
    return 0;
}
