extern "C" { void CMenuItem_dtor(void*, int); void CTextItem_dtor(void*, int); void EzNode__dtor(void*, int); }
extern "C" void fn_802DC388(char* p, int flags) {
    CMenuItem_dtor(p + 0x204, 2);
    CTextItem_dtor(p + 0x18, 2);
    EzNode__dtor(p, flags);
}
