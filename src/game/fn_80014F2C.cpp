#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801D5FBC(void*, void*, int);   // script object argument
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);

}

// Script: clear the caller's +0x604 word.
extern "C" void fn_80014F2C(char* a) {
    char* self = F(char*, a, 0xc8);
    if (self) F(int, self, 0x604) = 0;
}
