#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern char lbl_80345930[]; char* ts_PopInt(void*, void*); char* ts_GetVarInt(void*, int, const char*); void ts_PushInt(void*, void*, int); }
// Script: flag +0x25c of the caller (arg0 true) or of object arg1's named attachment.
extern "C" void Bear__HasCatapultTarget(char* a, void* b) {
    int mine = ts_PopInt(a, b) != 0;
    char* o = ts_PopInt(a, b);
    int r = 0;
    char* self = F(char*, a, 0xc8);
    if (mine) {
        r = F(int, self, 0x25c);
    } else if (o) {
        char* x = ts_GetVarInt(F(void*, o, 0x80), 3, lbl_80345930);
        if (x && F(int, x, 0x25c)) r = 1;
    }
    ts_PushInt(a, b, r);
}
