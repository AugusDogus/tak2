#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036E050[];              // vtable (+0x220)
extern char lbl_803764E4[], lbl_80377EAC[], lbl_80377EB8[];   // handler tables
void fn_8011A7C4(char*);                 // reset
}
// Ctor: vtable, three handler-table pointers, cleared state, then reset.
extern "C" char* fn_8011A688(char* o)
{
    F(char*, o, 0x220) = lbl_8036E050;
    F(char*, o, 0x1a4) = lbl_803764E4;
    F(char*, o, 0x1a8) = lbl_80377EAC;
    F(char*, o, 0x1ac) = lbl_80377EB8;
    F(int, o, 0x21c) = 0;
    F(int, o, 0) = 0;
    F(int, o, 0x1e8) = 0;
    F(int, o, 0x1f8) = 0;
    fn_8011A7C4(o);
    return o;
}
