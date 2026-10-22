#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char lbl_80389588[];
extern "C" char* fn_802C7870(char* p) {
    F(void*, p, 0x4038) = lbl_80389588;
    F(int, p, 0x0) = 0;
    return p;
}
