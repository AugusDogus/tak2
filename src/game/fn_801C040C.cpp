extern "C" int fn_80190E70(const char*);   // strlen
// Does the last path component have an extension?
extern "C" int fn_801C040C(const char* path)
{
    int n = fn_80190E70(path);
    while (--n > 0) {
        unsigned char c = path[n];
        if (c == '\\') break;
        if (c == '.') return 1;
    }
    return 0;
}
