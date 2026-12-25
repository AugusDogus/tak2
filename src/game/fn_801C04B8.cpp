extern "C" {
extern char lbl_8037A268[];              // "\\"
extern char lbl_8037A26C[];              // "."
int strcpy(char*, const char*);    // strcpy
int strlen(const char*);            // strlen
int strcat(char*, const char*);    // strcat
int Path__HasExtension(const char*);
void Path__StripExtension(char*);
}
// out = dir\name, with its extension replaced by ext when ext is given.
extern "C" char* Path__BuildWithExtension(char* out, const char* dir, const char* name, const char* ext)
{
    if (!dir) {
        out[0] = 0;
    } else {
        strcpy(out, dir);
        if (out[strlen(out) - 1] != '\\') strcat(out, lbl_8037A268);
    }
    strcat(out, name);
    if (ext) {
        if (Path__HasExtension(out)) Path__StripExtension(out);
        if (ext[0] != '.') strcat(out, lbl_8037A26C);
        strcat(out, ext);
    }
    return out;
}
