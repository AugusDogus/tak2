#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8035232C[];
extern char lbl_8034BB90[];
extern char lbl_8034EF94[];
extern char gEvents[];
char* fn_80099780(char*, char*, char*, char*, void*, int, float);
int fn_801D5A28(char*);
void CEventDispatcher_SendTo(char*, int, char*, char*, int);
void fn_8007FA3C(char*);
}
// Spawn a nightmare stalker at p and hand it to "tlaloc" (message 0x20119), then remove this object (owns its literals).
extern "C" void fn_8007C398(char* o, void* p)
{
    char* e = fn_80099780(lbl_8035232C, lbl_8035232C, lbl_8034BB90, lbl_8034BB90, p, -1, 0.0f);
    if (e) {
        F(float, e, 0x830) = 1.0f;
        F(unsigned, e, 0x10c) |= 0x20000;
        CEventDispatcher_SendTo(gEvents, 0x20119, e, o, fn_801D5A28(lbl_8034EF94));
    }
    fn_8007FA3C(o);
}
