extern "C" int strlen(const char*);   // strlen
// Does the last path component have an extension?
extern "C" int Path__HasExtension(const char* path)
{
    int n = strlen(path);
    while (--n > 0) {
        unsigned char c = path[n];
        if (c == '\\') break;
        if (c == '.') return 1;
    }
    return 0;
}
