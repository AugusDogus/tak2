#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char lbl_80384470[];
extern "C" char* fn_80280890(char* p) {
    F(void*, p, 0x0) = lbl_80384470;
    F(int, p, 0x4) = 0;
    F(int, p, 0x8) = 0;
    return p;
}
