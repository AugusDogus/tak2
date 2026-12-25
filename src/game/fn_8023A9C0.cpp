#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern float lbl_803803BC[];
extern int gActorSerial;
extern unsigned kLayer10000000;
extern char gScriptSystem[];
void* MemAlloc(int, int);
void* memset(void*, int, unsigned);
void fn_8023AFB8(void*);
int IdGenerator__Allocate(char*);
void* Heap_New(unsigned);
int fn_801C0F80(void);
int fn_8023D93C(void*, void*, int);
}
extern "C" void CActor_ctor(char* o) {
    int z = 0;
    void* m = MemAlloc(0x1cc, 8);
    F(void*, o, 0x80) = m;
    memset(m, 0, 0x1cc);
    char* b = F(char*, o, 0x80);
    F(char*, b, 0x94) = b + 0xb0;
    char* b2 = F(char*, o, 0x80);
    F(char*, b2, 0x100) = b2;
    fn_8023AFB8(o);
    F(int, o, 0x84) = z;
    F(float, o, 0x7c) = 1e+02f;
    F(int, o, 0x88) = z;
    F(int, o, 0x8c) = z;
    F(int, o, 0x90) = z;
    F(int, o, 0x10c) = z;
    F(int, o, 0xac) = z;
    F(unsigned, o, 0x10) |= kLayer10000000;
    F(int, o, 0x110) = gActorSerial++;
    F(int, o, 0xa0) = z;
    F(int, o, 0xa4) = z;
    F(int, o, 0x98) = z;
    F(int, o, 0x9c) = z;
    F(int, o, 0x94) = 1;
    F(int, o, 0x108) = IdGenerator__Allocate(gScriptSystem);
    F(int, o, 0x118) = z;
    void* x = Heap_New(0x10);
    F(int, o, 0xa8) = fn_8023D93C(x, o, fn_801C0F80());
}
