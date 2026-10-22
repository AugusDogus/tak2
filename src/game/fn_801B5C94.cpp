#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void fn_801B2934(void*, int); void fn_8025013C(void*, int); extern char lbl_80379690[]; extern char lbl_80379750[]; }
extern "C" void fn_801B5C94(char* o, int a) {
    F(char*, o, 0x190) = lbl_80379690;
    F(char*, o, 0x30) = lbl_80379750;
    fn_801B2934(o + 0x190, 0);
    fn_8025013C(o, a);
}
