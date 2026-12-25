extern "C" { extern char lbl_80386BA0[]; void CMenuItem_dtor(void* p, int a); void CTextItem_dtor(void* p, int a); void fn_802D9C94(void* p, int a); void EzNode__dtor(void* o, int a); }
extern "C" void fn_802CC880(char* o, int a) {
    *(char**)(o + 0x10) = lbl_80386BA0;
    CMenuItem_dtor(o + 0x68ac, 2);
    char* p1 = o + 0x636c;
    char* p2 = o + 0x5e2c;
    CTextItem_dtor(o + 0x66b4, 2);
    CMenuItem_dtor(o + 0x6518, 2);
    CMenuItem_dtor(p1, 2);
    CTextItem_dtor(o + 0x6174, 2);
    CMenuItem_dtor(o + 0x5fd8, 2);
    CMenuItem_dtor(p2, 2);
    CMenuItem_dtor(o + 0x5c90, 2);
    fn_802D9C94(o + 0x2f20, 2);
    fn_802D9C94(o + 0x1b0, 2);
    CMenuItem_dtor(o + 0x14, 2);
    EzNode__dtor(o, a);
}
