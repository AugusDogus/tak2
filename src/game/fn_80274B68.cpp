struct Rec {
    unsigned short id, id2;
    int flag;
    int x8;
    int xc;
    unsigned kind : 3;
    unsigned bits : 5;
    char name[0x100];
};
extern "C" {
extern int lbl_803D6DFC[];
char* fn_801BA0CC(int, int);             // aligned alloc
char* fn_80191044(char*, const char*, int);   // strncpy
char* fn_8030C630(const char*, int);     // strchr
unsigned short fn_80287E00(void);        // next id
unsigned short fn_8028E8C8(void);
}
// New record for name (stored with '\\' separators).
extern "C" Rec* fn_80274B68(const char* name, int flag)
{
    Rec* r = (Rec*)fn_801BA0CC(0x114, 8);
    r->x8 = 0;
    r->flag = flag;
    if (flag) r->xc = lbl_803D6DFC[0];
    else r->xc = 0;
    ((unsigned*)r)[4] &= 0x1fffffff;   // kind = 0 (top 3 bits of the word at +0x10)
    fn_80191044(r->name, name, 0x100);
    r->name[0xff] = 0;
    for (char* s = fn_8030C630(r->name, '/'); s; s = fn_8030C630(s, '/'))
        *s = '\\';
    r->id = fn_80287E00();
    r->id2 = fn_8028E8C8();
    return r;
}
