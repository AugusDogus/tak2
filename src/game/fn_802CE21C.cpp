extern "C" {
extern char lbl_80386770[];
int EzNode__ctor(void*);
int CTextItem_ctor(void*);
int CMenuItem_ctor(void*);
void fn_802CE2B4(void*, int);
void CMenuItem_AddChild(void*, void*);
}
extern "C" char* fn_802CE21C(char* o, int a)
{
    char* p = o + 0x204;
    EzNode__ctor(o);
    int n = 1;
    *(char**)(o + 0x10) = lbl_80386770;
    CTextItem_ctor(o + 0x18);
    do {
        CMenuItem_ctor(p);
        p += 0x19c;
    } while (n--);
    fn_802CE2B4(o, a);
    char* t = o + 0x18;
    p = o + 0x204;
    n = 2;
    do {
        CMenuItem_AddChild(t, p);
        p += 0x19c;
    } while (--n);
    return o;
}
