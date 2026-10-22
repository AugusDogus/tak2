#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802935D0(char*);
// Show the model, restart its effect, reset the timer from the definition and mark active.
extern "C" void fn_80084C54(char* o)
{
    F(float, o, 0x4c) = F(float, F(char*, o, 0), 0x2c);
    F(unsigned short, F(char*, o, 0x30), 2) &= ~1;
    if (F(char*, o, 0x38)) fn_802935D0(F(char*, o, 0x38));
    F(int, o, 0x48) = 1;
}
