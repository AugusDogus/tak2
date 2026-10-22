#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80373498[];             // vtable
}

// Set the vtable (vptr at +0xc4).
extern "C" char* fn_8004E568(char* p) {
    F(char*, p, 0xc4) = lbl_80373498;
    return p;
}
