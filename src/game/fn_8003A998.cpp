#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80038374(char*, int, int, int);   // read next token of the given kind

// Read the next script command id into +0x20c.
extern "C" int fn_8003A998(char* p) {
    if (!fn_80038374(p, 9, -1, -1)) return 0;
    F(int, p, 0x20c) = F(int, p, 0x1a0);
    return 1;
}
