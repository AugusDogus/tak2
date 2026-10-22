#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8037B8C0[]; extern char lbl_8038B258[]; extern char lbl_8038B2D8[]; void fn_80306A34(void*); }
extern "C" char* fn_802E7918(char* p) {
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 0;
    F(void*, p, 0x8) = lbl_8037B8C0;
    fn_80306A34(p + 0xc);
    F(void*, p, 0xc) = lbl_8038B258;
    F(void*, p, 0x8) = lbl_8038B2D8;
    F(int, p, 0x2c) = 0;
    return p;
}
