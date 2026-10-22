#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_80038374(char*, int, int, int);   // read next token of the given kind

// Read an animation channel id (kind 0x16); 0 if there is none.
extern "C" int fn_8003A9EC(char* p) {
    if (!fn_80038374(p, 0x16, -1, -1)) return 0;
    return F(int, p, 0x1a0);
}
