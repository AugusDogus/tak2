extern "C" {
extern char lbl_803819F0[];
extern char lbl_803819F4[];
int strcpy(char*, const char*);
int strlen(const char*);
int strcat(char*, const char*);
int strcasecmp(const char*, const char*);
}
extern "C" void Dba__BuildPath(const char* src, const char* dir, char* out)
{
    if (!dir) {
        strcpy(out, src);
    } else {
        strcpy(out, dir);
        int n = strlen(out);
        if (n > 0 && out[n - 1] != 0x5c) strcat(out, lbl_803819F0);
        strcat(out, src);
    }
    int m = strlen(out) - 4;
    if (m < 0 || strcasecmp(out + m, lbl_803819F4) != 0) strcat(out, lbl_803819F4);
}
