extern "C" {
extern char lbl_80385E90[];
int fn_802CD674(void*);
int CTextItem_ctor(void*);
int fn_802C8158(void*);
void CMenuItem_AddChild(void*, void*);
}
extern "C" char* fn_802D04E0(char* o)
{
    char* a = o + 0x5c80;
    fn_802CD674(o);
    char* b = o + 0x5e6c;
    char* c = o + 0x1a0;
    *(char**)(o + 0x198) = lbl_80385E90;
    CTextItem_ctor(a);
    fn_802C8158(b);
    CMenuItem_AddChild(c, a);
    CMenuItem_AddChild(c, b);
    return o;
}
