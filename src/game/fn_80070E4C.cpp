#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80181DD8(char*, int);
void fn_80181DB4(char*, int);
int fn_80070F98(char*);
void fn_80070FA0(char*);
void fn_802A5DD0(void (*)());
void fn_800742D0();
}
// Constructor of the replay/record state: clear the three channels and all counters, allocate buffers.
extern "C" char* fn_80070E4C(char* o)
{
    fn_80181DD8(o, 0);
    for (int i = 0; i <= 2; i++) fn_80181DB4(o, i);
    F(int, o, 0x48) = 0;
    F(int, o, 0x20) = 0;
    F(int, o, 0x18) = 0;
    F(int, o, 0x24) = 0;
    F(int, o, 0x28) = 0;
    F(int, o, 0x10) = 0;
    F(int, o, 0x4) = -1;
    F(int, o, 0x4c) = 0;
    F(int, o, 0x50) = 0;
    F(int, o, 0x14) = 0;
    F(int, o, 0x8) = fn_80070F98(o);
    F(int, o, 0x38) = 0;
    F(int, o, 0x44) = -1;
    F(int, o, 0x54) = 1;
    fn_80070FA0(o);
    fn_802A5DD0(fn_800742D0);
    return o;
}
