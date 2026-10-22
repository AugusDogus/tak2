extern "C" {
extern char lbl_8037B0A0[];
extern char lbl_8037B0B8[];
void fn_80190DEC(char*, const char*);
int fn_80190E70(const char*);
void fn_80190CB4(char*, const char*);
char* fn_8030C7F0(const char*, int);
char* fn_8030C630(const char*, int);
}
extern "C" char* fn_801CB820(char* out, const char* dir, const char* name, const char* ext)
{
    if (!dir) {
        out[0] = 0;
    } else {
        fn_80190DEC(out, dir);
        if (fn_80190E70(out) != 0) {
            if (out[fn_80190E70(out) - 1] != 0x5c) fn_80190CB4(out, lbl_8037B0A0);
        }
    }
    fn_80190CB4(out, name);
    if (ext) {
        const char* p = fn_8030C7F0(name, 0x5c);
        if (!p) p = name;
        if (!fn_8030C630(p, 0x2e)) {
            fn_80190CB4(out, lbl_8037B0B8);
            fn_80190CB4(out, ext);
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
