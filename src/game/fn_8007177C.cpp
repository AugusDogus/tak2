#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Levels { S32 pad0; S32 cur; S32 prev; };
extern "C" {
extern Levels lbl_803C64B4;
void fn_80071000(char*);
int fn_80071088(char*);
void fn_80071290(char*, int);
void fn_800714AC(char*);
}
// Build a save record for slot x with the level temporarily set to 99, then release it.
extern "C" void fn_8007177C(char* o, int x)
{
    F(int, o, 0x38) = x;
    fn_80071000(o);
    Levels* l = &lbl_803C64B4;
    int a = F(int, o, 0x4c);
    int b = F(int, o, 0x50);
    int c = l->cur;
    l->cur = 99;
    F(int, o, 0x4c) = 0;
    F(int, o, 0x50) = 1;
    F(char*, o, 0x20) = F(char*, o, 0x30) + 0x140;
    fn_80071290(o, fn_80071088(o));
    fn_800714AC(o);
    F(int, o, 0x4c) = a;
    F(int, o, 0x50) = b;
    l->cur = c;
    fn_80071000(o);
}
