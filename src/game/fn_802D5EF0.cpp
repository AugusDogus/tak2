extern "C" { extern char lbl_80385A08[]; int EzNode__ctor(void* o); int CMenuItem_ctor(void* p); int CTextItem_ctor(void* p); void CMenuItem_AddChild(void* a, void* b); }
extern "C" char* fn_802D5EF0(char* o) {
    EzNode__ctor(o);
    *(char**)(o + 0x10) = lbl_80385A08;
    CMenuItem_ctor(o + 0x14);
    { char* p = o + 0x1b0; int n = 7; do { CTextItem_ctor(p); p += 0x1ec; } while (n-- != 0); }
    { char* a = o + 0x14; char* p = o + 0x1b0; int n = 8; do { CMenuItem_AddChild(a, p); p += 0x1ec; } while (--n != 0); }
    return o;
}
