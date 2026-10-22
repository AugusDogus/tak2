#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_802AB650(void* p, int);
void fn_801DDB7C(char* self, int pa4) {
    int v = fn_802AB650(self, pa4) != 0;
    F(int, F(char*, self, 0xc8), 0x4f0) = v;
}
}
