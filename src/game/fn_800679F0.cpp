#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char gEvents[];
void CEventDispatcher_Send(char*, int, int, int, int);
}
// Set the fog value (old one kept at +0x1c0c), post message 0x40005, return the old value.
extern "C" float fn_800679F0(char* g, float v)
{
    float old = F(float, g, 0x1c08);
    F(float, g, 0x1c08) = v;
    F(float, g, 0x1c0c) = old;
    CEventDispatcher_Send(gEvents, 0x40005, 0, 0, 0);
    return F(float, g, 0x1c0c);
}
