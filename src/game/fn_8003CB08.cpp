#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80370730[];             // vtable
extern char lbl_80373740[];             // base vtable
void CTextItem_dtor(void*, int);           // member destructors
void CMenuItem_dtor(void*, int);
void fn_80043D10(void*, int);
}

// Front-end destructor.
extern "C" void fn_8003CB08(char* p, int flags) {
    char* m = p + 0xc;
    F(char*, p, 0x0) = lbl_80370730;
    CTextItem_dtor(m + 0x46804, 2);
    CMenuItem_dtor(m + 0x46668, 2);
    fn_80043D10(m, 2);
    F(char*, p, 0x0) = lbl_80373740;
    if (flags & 1) ::operator delete(p);
}
