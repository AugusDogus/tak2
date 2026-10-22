#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80404EDC;
extern char lbl_80350930[];
void fn_80055000(char*, char*, int);
}
// Clear the "bossFightRunning" flag and mark this state done.
extern "C" void fn_800675BC(char* s)
{
    fn_80055000(lbl_80404EDC + 0x15c, lbl_80350930, 0);
    F(int, s, 0x28) = 1;
}
