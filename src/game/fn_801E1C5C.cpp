#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char* fn_801E1C5C(char* p) {
    F(int, p, 0x0) = 0;
    F(int, p, 0x4) = 0;
    F(int, p, 0x8) = 0;
    F(int, p, 0xc) = 0;
    return p;
}
