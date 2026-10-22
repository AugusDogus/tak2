extern "C" {
extern const char** lbl_80405680;        // {pattern, replacement} pairs, 0-terminated
void fn_80190DEC(char*, const char*);    // strcpy
void fn_8030C6CC(char*);                 // lower-case in place
char* fn_80191110(char*, const char*);   // strstr
void fn_80190CB4(char*, const char*);    // strcat
}
// Resource file name: lower-cased copy of name with the first matching table pattern (and the
// rest of the name) replaced.
extern "C" void fn_801BFD08(char* path, const char* name)
{
    const char** t = lbl_80405680;
    fn_80190DEC(path, name);
    fn_8030C6CC(path);
    if (t && t[0]) {
        do {
            char* p = fn_80191110(path, t[0]);
            if (p) {
                *p = 0;
                fn_80190CB4(path, t[1]);
                return;
            }
            t += 2;
        } while (t[0]);
    }
}
