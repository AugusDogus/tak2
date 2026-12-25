extern "C" int strlen(const char*);   // strlen
// Does s contain a '\\' before its last character?
extern "C" int Path__HasDirectorySeparator(const char* s)
{
    int n = strlen(s) - 1;
    if (n <= 0) return 0;
    for (int i = 0; i < n; i++)
        if (s[i] == '\\') return 1;
    return 0;
}
