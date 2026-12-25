#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80372D18[];             // vtable
int CMenuItem_ctor(void*);                // sprite constructor
void fn_8003DB28(char*, int);
}

// List menu constructor: no current or previous item yet.
extern "C" char* fn_8003D73C(char* p) {
    CMenuItem_ctor(p);
    F(int, p, 0x1a0) = 0;
    F(char*, p, 0x198) = lbl_80372D18;
    F(int, p, 0x1a4) = 0;
    fn_8003DB28(p, 0);
    return p;
}
