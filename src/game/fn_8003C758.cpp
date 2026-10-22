#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D703C(void*);

// Leave the title: release the text layer and go to state 2.
extern "C" int fn_8003C758(char* p) {
    fn_802D703C(p + 0x18);
    F(int, p, 0xee4) = 2;
    return 1;
}
