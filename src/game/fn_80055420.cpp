#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8034FEA8[];
void* memset(void*, int, unsigned int);
}

// Reset the stats block.
extern "C" char* fn_80055420(char* p) {
    memset(p, 0, 0x324);
    F(char, p, 0xd) = 4;
    F(char, p, 0x79) = 6;
    F(char, p, 0x3d) = 0x1e;
    F(char, p, 0x49) = 0x1e;
    F(char, p, 0xfd) = 6;
    F(char, p, 0x115) = 6;
    F(char, p, 0x265) = 0x14;
    F(char, p, 0x271) = 6;
    F(char, p, 0x2f5) = 3;
    F(char, p, 0x301) = 3;
    F(char, p, 0x30d) = 3;
    F(char, p, 0x319) = 3;
    F(int, p, 0x32c) = 0;
    F(float, p, 0x328) = lbl_8034FEA8[0];
    F(int, p, 0x324) = 0;
    return p;
}
