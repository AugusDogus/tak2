#define F(T, p, off) (*(T*)((char*)(p) + (off)))

// Current item (the first when none is selected).
extern "C" char* fn_8003DB30(char* m) {
    if (!F(char*, m, 0x1a0)) F(char*, m, 0x1a0) = F(char*, m, 0x4);
    return F(char*, m, 0x1a0);
}
