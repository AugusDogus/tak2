#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char lbl_803894B0[];
extern "C" char* fn_802D65E4(char* p) {
    F(void*, p, 0x8) = lbl_803894B0;
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 0;
    return p;
}
