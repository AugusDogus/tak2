#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char lbl_8037B938[];
extern "C" char* fn_801CE078(char* p) {
    F(void*, p, 0x4) = lbl_8037B938;
    F(int, p, 0x0) = 0;
    F(int, p, 0x8) = 0;
    return p;
}
