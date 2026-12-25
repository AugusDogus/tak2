#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int ts_PopInt(void* p, int);
void Floater__SetPathKeepOriginalOrient(char* self, int pa4) {
    int v = ts_PopInt(self, pa4) != 0;
    F(int, F(char*, self, 0xc8), 0x48c) = v;
}
}
