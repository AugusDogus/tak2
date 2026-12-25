#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern float lbl_8034C674[];
extern float lbl_8034C678[];
extern float lbl_8034C67C[];
char* fn_8003DB4C(char*);               // previous item
void Sphere__EnsureAnimSet(void*, int);
void UiAnimator__ClearKeys(void*);                // clear keys
void fn_802C6DA8(void*, float, float);  // add key
void fn_802C71CC(void*, int);
void UiAnimator__Restart(void*, int);
}

// Deselect animation for the previously selected item: both channels go from their current
// value back over two keys.
extern "C" void fn_8003E5D0(char* s) {
    char* it = fn_8003DB4C(s + 0x10);
    if (!it) return;
    if (!F(void*, it, 0x4ec)) Sphere__EnsureAnimSet(it + 0x388, 0);
    UiAnimator__ClearKeys(F(char*, it, 0x4ec) + 0xf4);
    fn_802C6DA8(F(char*, it, 0x4ec) + 0xf4, lbl_8034C674[0], F(float, it, 0x3bc));
    fn_802C6DA8(F(char*, it, 0x4ec) + 0xf4, lbl_8034C678[0], lbl_8034C67C[0]);
    fn_802C71CC(F(char*, it, 0x4ec) + 0xf4, 1);
    UiAnimator__Restart(F(char*, it, 0x4ec) + 0xf4, 0);
    UiAnimator__ClearKeys(F(char*, it, 0x4ec) + 0x124);
    fn_802C6DA8(F(char*, it, 0x4ec) + 0x124, lbl_8034C674[0], F(float, it, 0x3c0));
    fn_802C6DA8(F(char*, it, 0x4ec) + 0x124, lbl_8034C678[0], lbl_8034C67C[0]);
    fn_802C71CC(F(char*, it, 0x4ec) + 0x124, 1);
    UiAnimator__Restart(F(char*, it, 0x4ec) + 0x124, 0);
}
