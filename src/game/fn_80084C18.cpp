#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int Emitter__Deactivate(char*);
// Hide the model (flag bit 0) and stop its effect.
extern "C" int fn_80084C18(char* o)
{
    F(unsigned short, F(char*, o, 0x30), 2) |= 1;
    if (F(char*, o, 0x38)) Emitter__Deactivate(F(char*, o, 0x38));
}
