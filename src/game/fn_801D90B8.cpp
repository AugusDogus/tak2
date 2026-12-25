#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern unsigned lbl_8040706C; extern unsigned lbl_80407070; }
extern "C" void Protagonist__SetInteractionHintJuggernaut(char* p) {
    char* o = F(char*, p, 0xc8);
    F(unsigned, o, 0x128) = (F(unsigned, o, 0x128) & ~lbl_8040706C) | lbl_80407070;
}
