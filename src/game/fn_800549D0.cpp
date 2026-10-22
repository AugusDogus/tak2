#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80373510[];             // vtable
void fn_80054A40(void*);
}

// Flag store constructor (vptr at +0x500c).
extern "C" char* fn_800549D0(char* p) {
    F(char*, p, 0x500c) = lbl_80373510;
    fn_80054A40(p);
    return p;
}
