#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_8038B440[]; void fn_802E0784(void*); }
extern "C" char* fn_802E631C(char* p) {
    fn_802E0784(p);
    F(void*, p, 0x0) = lbl_8038B440;
    F(int, p, 0x3b8) = 0;
    F(int, p, 0x3bc) = 0;
    return p;
}
