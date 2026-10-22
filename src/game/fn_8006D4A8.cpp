#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* lbl_80405788;
extern char lbl_80352188[];
extern char lbl_80352198[];
void fn_8025B694(char*, int);
void fn_8025D4B0(char*, int, int);
void fn_8025CD2C(char*, char*);
void fn_801C0708(void);
void fn_8025BD5C(char*);
}
// Tear down the level's sound environment ("Plants", "EnvironmentalAI" banks).
extern "C" void fn_8006D4A8(char* g)
{
    fn_8025B694(lbl_80405788, 1);
    fn_8025D4B0(lbl_80405788, F(int, g, 0x38a4), 0);
    char* l = lbl_80405788;
    F(int, g, 0x38a4) = 0;
    fn_8025CD2C(l, lbl_80352198);
    fn_8025CD2C(lbl_80405788, lbl_80352188);
    fn_801C0708();
    fn_8025BD5C(lbl_80405788);
}
