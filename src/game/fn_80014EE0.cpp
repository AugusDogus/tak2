#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
extern float lbl_803466C8[];
void fn_8009B680(void*);
void CActor_MarkForDeath(void*, float);
}

// Script (object): fn_8009B680 then CActor_MarkForDeath(object, const).
extern "C" void Pickup__Destroy(char* a, void* b) {
    char* o = ts_PopActor(a, b, 1);
    if (o) {
        fn_8009B680(o);
        CActor_MarkForDeath(o, lbl_803466C8[0]);
    }
}
