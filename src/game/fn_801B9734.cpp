extern "C" { char* fn_80190DEC(char*, const char*); char* fn_80190CB4(char*, const char*); }
// dst = ext + name + base with backslashes turned into slashes.
extern "C" void fn_801B9734(const char* base, char* dst, const char* name, const char* ext) {
    fn_80190DEC(dst, ext);
    fn_80190CB4(dst, name);
    fn_80190CB4(dst, base);
    for (char* p = dst; *p; p++) {
        if (*p == '\\') *p = '/';
    }
}
