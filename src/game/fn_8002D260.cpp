#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, int*);
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);

}

// Script (object): push object +0x34c -> +0 -> +0.
extern "C" void fn_8002D260(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_802AB564(a, b, F(int, F(char*, F(char*, o, 0x34c), 0), 0));
}
