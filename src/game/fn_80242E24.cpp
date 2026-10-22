#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80381208[]; void fn_8023DE0C(void*, int); }
extern "C" char* fn_80242E24(char* p, int pa4) {
    fn_8023DE0C(p, pa4);
    F(void*, p, 0x8) = lbl_80381208;
    F(int, p, 0x10) = 0;
    F(int, p, 0xc) = 0;
    return p;
}
