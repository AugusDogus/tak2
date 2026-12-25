extern "C" {
extern const char** lbl_80405680;        // {pattern, replacement} pairs, 0-terminated
int strcpy(char*, const char*);    // strcpy
void strlwr(char*);                 // lower-case in place
char* strstr(char*, const char*);   // strstr
int strcat(char*, const char*);    // strcat
}
// Resource file name: lower-cased copy of name with the first matching table pattern (and the
// rest of the name) replaced.
extern "C" void File__RemapPath(char* path, const char* name)
{
    const char** t = lbl_80405680;
    strcpy(path, name);
    strlwr(path);
    if (t && t[0]) {
        do {
            char* p = strstr(path, t[0]);
            if (p) {
                *p = 0;
                strcat(path, t[1]);
                return;
            }
            t += 2;
        } while (t[0]);
    }
}
