#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_80293654(char*);
// Hide the model (flag bit 0) and stop its effect.
extern "C" void fn_80084C18(char* o)
{
    F(unsigned short, F(char*, o, 0x30), 2) |= 1;
    if (F(char*, o, 0x38)) fn_80293654(F(char*, o, 0x38));
}
