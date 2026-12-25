#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern float lbl_803D5278[];            // frame time
int fn_8003C758(char*, float);
int fn_8003C8D8(char*, float);
int fn_8003C950(char*, float);
int fn_8003C944(char*, float);
int fn_8003C960(char*, float);
void UiAnimator__UpdateAll(float);
void fn_802D2420(void);
void fn_80299120(int);
void fn_80299188(void);
}

// Title screen frame: run the current state, then update and draw the screen. (The result is
// undefined for an unknown state, as in the original.)
extern "C" int fn_8003C968(char* p) {
    float dt = lbl_803D5278[0];
    int r;
    switch (F(int, p, 0xee4)) {
    case 0: r = fn_8003C758(p, dt); break;
    case 1: r = fn_8003C8D8(p, dt); break;
    case 4: r = fn_8003C950(p, dt); break;
    case 2: r = fn_8003C944(p, dt); break;
    case 5: r = fn_8003C960(p, dt); break;
    }
    UiAnimator__UpdateAll(dt);
    fn_802D2420();
    fn_80299120(1);
    fn_80299188();
    fn_80299188();
    fn_80299120(0);
    return r;
}
