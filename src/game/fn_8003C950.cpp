#define F(T, p, off) (*(T*)((char*)(p) + (off)))

// Title state 4: go to state 5.
extern "C" int fn_8003C950(char* p, float) {
    F(int, p, 0xee4) = 5;
    return 0;
}
