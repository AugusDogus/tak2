#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern float lbl_80385128[]; extern float lbl_8038512C[]; extern float lbl_80385130[]; extern float lbl_80385134[];
extern float lbl_80385138[]; extern float lbl_8038513C[]; extern float lbl_80385140[]; extern float lbl_80385144[];
void Sphere__EnsureAnimSet(char*, int);
void fn_802D1F1C(char*);
void fn_802C71CC(char*, int);
void UiAnimator__Restart(char*, int);
void fn_802C6DA8(char*, float, float);
void UiAnimator__AppendKey(float, float, char*);
void fn_802C715C(char*, float);
}
extern "C" void fn_802CCE60(char* o, int flag) {
    Sphere__EnsureAnimSet(o + 0x2f20, 0);
    if (flag) {
        fn_802C71CC(F(char*, o, 0x3084) + 0x214, 1);
        fn_802C6DA8(F(char*, o, 0x3084) + 0x214, lbl_80385128[0], lbl_8038512C[0]);
        UiAnimator__AppendKey(lbl_80385130[0], lbl_80385134[0], F(char*, o, 0x3084) + 0x214);
        UiAnimator__AppendKey(lbl_80385138[0], lbl_8038512C[0], F(char*, o, 0x3084) + 0x214);
        UiAnimator__Restart(F(char*, o, 0x3084) + 0x214, 1);
        fn_802C71CC(F(char*, o, 0x3084) + 0xf4, 1);
        fn_802C6DA8(F(char*, o, 0x3084) + 0xf4, lbl_80385128[0], lbl_8038513C[0]);
        UiAnimator__AppendKey(lbl_8038513C[0], lbl_80385140[0], F(char*, o, 0x3084) + 0xf4);
        UiAnimator__AppendKey(lbl_8038513C[0], lbl_8038513C[0], F(char*, o, 0x3084) + 0xf4);
        UiAnimator__Restart(F(char*, o, 0x3084) + 0xf4, 1);
        fn_802C71CC(F(char*, o, 0x3084) + 0x124, 1);
        fn_802C6DA8(F(char*, o, 0x3084) + 0x124, lbl_80385128[0], lbl_8038513C[0]);
        UiAnimator__AppendKey(lbl_80385144[0], lbl_8038513C[0], F(char*, o, 0x3084) + 0x124);
        UiAnimator__AppendKey(lbl_8038513C[0], lbl_80385140[0], F(char*, o, 0x3084) + 0x124);
        UiAnimator__AppendKey(lbl_8038513C[0], lbl_8038513C[0], F(char*, o, 0x3084) + 0x124);
        fn_802C715C(F(char*, o, 0x3084) + 0x124, lbl_80385144[0]);
        UiAnimator__Restart(F(char*, o, 0x3084) + 0x124, 1);
    } else {
        fn_802D1F1C(F(char*, o, 0x3084));
    }
}
