#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);

}

// Script: clear the caller's +0x604 word.
extern "C" void Pickup__DisableBlowUp(char* a) {
    char* self = F(char*, a, 0xc8);
    if (self) F(int, self, 0x604) = 0;
}
