#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern int gRequestedLevel[];
void fn_80071000(char*);
int fn_80071FB4(char*);
int fn_8007220C(char*);
void fn_80071314(char*, int);
}
// Load a save: header first, then the level data, then the settings block; returns the first error.
extern "C" int fn_80071C78(char* o)
{
    fn_80071000(o);
    int r = fn_80071FB4(o);
    if (!r) {
        gRequestedLevel[0] = F(int, F(char*, o, 0x20), 0x40);
        r = fn_8007220C(o);
        if (!r) fn_80071314(o, 0);
    }
    fn_80071000(o);
    return r;
}
