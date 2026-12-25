extern "C" {
extern char lbl_8037B0A0[];
extern char lbl_8037B0B8[];
int strcpy(char*, const char*);
int strlen(const char*);
int strcat(char*, const char*);
char* strrchr(const char*, int);
char* strchr(const char*, int);
}
extern "C" char* Path__JoinWithExtension(char* out, const char* dir, const char* name, const char* ext)
{
    if (!dir) {
        out[0] = 0;
    } else {
        strcpy(out, dir);
        if (strlen(out) != 0) {
            if (out[strlen(out) - 1] != 0x5c) strcat(out, lbl_8037B0A0);
        }
    }
    strcat(out, name);
    if (ext) {
        const char* p = strrchr(name, 0x5c);
        if (!p) p = name;
        if (!strchr(p, 0x2e)) {
            strcat(out, lbl_8037B0B8);
            strcat(out, ext);
        }
    }
    char* q = out;
    if (*q) {
        do {
            if (*q == 0x2f) *q = 0x5c;
            q++;
        } while (*q);
    }
    return out;
}
