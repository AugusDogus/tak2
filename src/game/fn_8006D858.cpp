#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404EDC;
extern char lbl_803521E4[];
extern char lbl_8034BB90[];
char* fn_80055060(char*, char*, char*, int, int, int);
char* fn_80055084(char*, char*, char*, int, int, int, char*);
}
// For every "voice" setting whose 0xff00 field equals v, keep only that field; then clear +0x38d8.
extern "C" void fn_8006D858(char* g, int v)
{
    for (char* o = fn_80055060(lbl_80404EDC + 0x15c, lbl_803521E4, lbl_8034BB90, -1, 0, 1); o;
         o = fn_80055084(lbl_80404EDC + 0x15c, lbl_803521E4, lbl_8034BB90, -1, 0, 1, o)) {
        int t = F(int, o, 0x3c) & 0xff00;
        if (t == v) F(int, o, 0x3c) = t;
    }
    F(int, g, 0x38d8) = 0;
}
