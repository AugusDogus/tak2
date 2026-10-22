#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80038374(char*, int, int, int);   // read next token of the given kind

// Read a colour (three floats) into +0xc8.
extern "C" int fn_8003A498(char* p) {
    if (!fn_80038374(p, 0x25, -1, -1)) return 0;
    F(float, p, 0xc8) = F(float, p, 0x1a4);
    if (!fn_80038374(p, 0x26, -1, -1)) return 0;
    F(float, p, 0xcc) = F(float, p, 0x1a4);
    if (!fn_80038374(p, 0x27, -1, -1)) return 0;
    F(float, p, 0xd0) = F(float, p, 0x1a4);
    return 1;
}
