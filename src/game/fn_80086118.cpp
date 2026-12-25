#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void Instance__StartAnimation(char*, char*, void*, int, void*, int, int);
// Play an animation on the model (flag 0x100 = looping).
extern "C" void fn_80086118(char* o, void* anim, int flags, void* b)
{
    if (flags & 0x100) Instance__StartAnimation(o, F(char*, o, 0x30), anim, flags, b, 0, 1);
    else Instance__StartAnimation(o, F(char*, o, 0x30), anim, flags, b, 0, 0);
}
