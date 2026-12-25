extern "C" { char* strcpy(char*, const char*); char* strcat(char*, const char*); }
// dst = ext + name + base with backslashes turned into slashes.
extern "C" void Path__Join(const char* base, char* dst, const char* name, const char* ext) {
    strcpy(dst, ext);
    strcat(dst, name);
    strcat(dst, base);
    for (char* p = dst; *p; p++) {
        if (*p == '\\') *p = '/';
    }
}
