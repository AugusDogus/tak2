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
char* MemAlloc(int, int);             // aligned alloc
char* strncpy(char*, const char*, int);   // strncpy
char* strchr(const char*, int);     // strchr
unsigned short WindMgr__AllocateGroupId(void);        // next id
unsigned short ParticleMgr__AllocateGroupId(void);
}
// New record for name (stored with '\\' separators).
extern "C" Rec* Database__CreateHandle(const char* name, int flag)
{
    Rec* r = (Rec*)MemAlloc(0x114, 8);
    r->x8 = 0;
    r->flag = flag;
    if (flag) r->xc = lbl_803D6DFC[0];
    else r->xc = 0;
    ((unsigned*)r)[4] &= 0x1fffffff;   // kind = 0 (top 3 bits of the word at +0x10)
    strncpy(r->name, name, 0x100);
    r->name[0xff] = 0;
    for (char* s = strchr(r->name, '/'); s; s = strchr(s, '/'))
        *s = '\\';
    r->id = WindMgr__AllocateGroupId();
    r->id2 = ParticleMgr__AllocateGroupId();
    return r;
}
