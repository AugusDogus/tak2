extern "C" { void CTextItem_dtor(void*, int); void CMenuItem_dtor(void*, int); void CMenuItem_dtor(void*, int); }
extern "C" void fn_802DC180(char* p, int flags) {
    CTextItem_dtor(p + 0x348, 2);
    CMenuItem_dtor(p + 0x1ac, 2);
    CMenuItem_dtor(p, flags);
}
