#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_8027342C(int);                  // first object of a type
char* fn_8027345C(void);                 // next
void fn_802730E8(char*);                 // unregister
void fn_801BF510(char*, int);            // stream dtor
}
// Delete the registered streams (all of them, or the ones without data when all != 1).
extern "C" void fn_801BFE2C(int all)
{
    for (char* o = fn_8027342C(0x12); o; o = fn_8027345C()) {
        if (!F(int, o, 8) || all == 1) {
            fn_802730E8(o);
            if (o) fn_801BF510(o, 3);
        }
    }
}
