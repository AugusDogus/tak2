extern "C" int fn_80190E70(const char*);   // strlen
// Remove the extension of the last path component.
extern "C" void fn_801C0464(char* path)
{
    int n = fn_80190E70(path);
    while (--n > 0) {
        signed char c = path[n];
        if (c == '\\') break;
        if (c == '.') {
            path[n] = 0;
            break;
        }
    }
}
