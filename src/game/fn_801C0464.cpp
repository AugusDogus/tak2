extern "C" int strlen(const char*);   // strlen
// Remove the extension of the last path component.
extern "C" void Path__StripExtension(char* path)
{
    int n = strlen(path);
    while (--n > 0) {
        signed char c = path[n];
        if (c == '\\') break;
        if (c == '.') {
            path[n] = 0;
            break;
        }
    }
}
