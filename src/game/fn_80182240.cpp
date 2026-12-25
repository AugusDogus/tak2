extern "C" { void CTextItem_dtor(void*, int); void CMenuItem_dtor(void*, int); void fn_8005F980(void*, int); }
extern "C" void fn_80182240(char* p, int flags) {
    CTextItem_dtor(p + 0x168c, 2);
    CMenuItem_dtor(p + 0x14f0, 2);
    fn_8005F980(p, flags);
}
