#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CDD90(void*, float, int);
// Close the message box (fade time 0.2) and mark it answered.
extern "C" void fn_8005CB90(char* s)
{
    fn_802CDD90(s + 0x1c558, 0.2f, 0);
    F(int, s, 0x6cf2c) = 1;
    F(int, s, 0x6cf28) = 0;
}
