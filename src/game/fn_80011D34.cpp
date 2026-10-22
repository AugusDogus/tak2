#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801D5FBC(void*, void*, int);  // script object argument
void fn_802AB564(void*, void*, int);
}

// Script (object): bit 0 of the object's actor flags (+0x80 -> +0x2).
extern "C" void fn_80011D34(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_802AB564(a, b, F(unsigned short, F(char*, o, 0x80), 0x2) & 1);
}
