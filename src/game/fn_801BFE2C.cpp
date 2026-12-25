#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_8027342C(int);                  // first object of a type
char* fn_8027345C(void);                 // next
void Database__UnloadType(char*);                 // unregister
void File_Close(char*, int);            // stream dtor
}
// Delete the registered streams (all of them, or the ones without data when all != 1).
extern "C" void File__DestroyAll(int all)
{
    for (char* o = fn_8027342C(0x12); o; o = fn_8027345C()) {
        if (!F(int, o, 8) || all == 1) {
            Database__UnloadType(o);
            if (o) File_Close(o, 3);
        }
    }
}
