#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// PORT: `struct Heap { char pad[0xc]; virtual v0..v17; virtual Alloc(int); ... }` -> guest vtable call
// (vptr at +0xc, slot 18 = Alloc).
extern "C" char* lbl_804055C0;
extern "C" void fn_80070FA0(char* o)
{
    char* b = gvcall<char*>((void*)lbl_804055C0, 0xc, 18, 0x1a5f0);
    F(char*, o, 0x30) = b + 0x10;
    F(char*, o, 0x40) = b;
    F(char*, o, 0x34) = b + 0x1f0;
}
