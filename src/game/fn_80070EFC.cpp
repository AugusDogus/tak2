#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_80070F98(char*);
void* memset(void*, int, unsigned long);
}
// Reset the replay/record state and clear its buffers.
extern "C" void fn_80070EFC(char* o)
{
    F(int, o, 0x4) = -1;
    F(int, o, 0x54) = 1;
    F(int, o, 0x20) = 0;
    F(int, o, 0x18) = 0;
    F(int, o, 0x24) = 0;
    F(int, o, 0x4c) = 0;
    F(int, o, 0x50) = 0;
    F(int, o, 0x8) = fn_80070F98(o);
    F(int, o, 0x44) = -1;
    memset(F(char*, o, 0x40), 0, 0x10);
    memset(F(char*, o, 0x30), 0, 0x1e0);
    memset(F(char*, o, 0x34), 0, 0x1a400);
}
