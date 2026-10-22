#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8038B258[]; extern char lbl_8038B2D8[]; void fn_802E7B50(void*); void fn_80306A68(void*, int); void fn_801CEC4C(void*, int); }
extern "C" void fn_802E7980(char* p, int flags) {
    F(void*, p, 0xc) = lbl_8038B258;
    F(void*, p, 0x8) = lbl_8038B2D8;
    fn_802E7B50(p);
    fn_80306A68(p + 0xc, 0);
    fn_801CEC4C(p, flags);
}
