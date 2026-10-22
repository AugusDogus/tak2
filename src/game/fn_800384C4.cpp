#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80038374(char*, int, int, int);   // read next token of the given kind

// Peek: read any token and keep it if it is of the given kind, else rewind (1 if kept).
extern "C" int fn_800384C4(char* p, int kind) {
    int pos = F(int, p, 0x20);
    if (!fn_80038374(p, -1, -1, -1)) return 0;
    if (F(int, p, 0x198) == kind) return 1;
    F(int, p, 0x20) = pos;
    return 0;
}
