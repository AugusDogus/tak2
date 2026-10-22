extern "C" {
extern char lbl_8037A268[];              // "\\"
extern char lbl_8037A26C[];              // "."
void fn_80190DEC(char*, const char*);    // strcpy
int fn_80190E70(const char*);            // strlen
void fn_80190CB4(char*, const char*);    // strcat
int fn_801C040C(const char*);
void fn_801C0464(char*);
}
// out = dir\name, with its extension replaced by ext when ext is given.
extern "C" char* fn_801C04B8(char* out, const char* dir, const char* name, const char* ext)
{
    if (!dir) {
        out[0] = 0;
    } else {
        fn_80190DEC(out, dir);
        if (out[fn_80190E70(out) - 1] != '\\') fn_80190CB4(out, lbl_8037A268);
    }
    fn_80190CB4(out, name);
    if (ext) {
        if (fn_801C040C(out)) fn_801C0464(out);
        if (ext[0] != '.') fn_80190CB4(out, lbl_8037A26C);
        fn_80190CB4(out, ext);
    }
    return out;
}
