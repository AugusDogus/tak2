#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char* gSound;
extern char lbl_80352188[];
extern char lbl_80352198[];
void fn_8025B694(char*, int);
int Audio__DestroySfxPlayer(char*, int, int);
int fn_8025CD2C(char*, char*);
void fn_801C0708(void);
int Audio__PopAllLevelScopes(char*);
}
// Tear down the level's sound environment ("Plants", "EnvironmentalAI" banks).
extern "C" void fn_8006D4A8(char* g)
{
    fn_8025B694(gSound, 1);
    Audio__DestroySfxPlayer(gSound, F(int, g, 0x38a4), 0);
    char* l = gSound;
    F(int, g, 0x38a4) = 0;
    fn_8025CD2C(l, lbl_80352198);
    fn_8025CD2C(gSound, lbl_80352188);
    fn_801C0708();
    Audio__PopAllLevelScopes(gSound);
}
