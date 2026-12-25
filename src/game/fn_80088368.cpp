#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern int lbl_8040706C;
int ActorTypeIdFromName(char*);
}
// Resolve the object's type id from its name; type 0x1b also gets its default parameter.
extern "C" void fn_80088368(void* a, char* o)
{
    int id = ActorTypeIdFromName(o + 0x1b8);
    F(int, o, 0x1fc) = id;
    if (id == 0x1b) F(int, o, 0x128) = lbl_8040706C;
}
