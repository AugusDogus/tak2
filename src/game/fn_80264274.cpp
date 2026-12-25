extern "C" {
void* Sfx3DPlayer__GetVoice(float x, int, int);
void Voice3D__SetMaxDistanceOffset(void* p, float x);
int fn_80264274(float x, int pa3, int pa4) {
    void* p = Sfx3DPlayer__GetVoice(x, pa3, pa4);
    if (p == 0) return 0;
    Voice3D__SetMaxDistanceOffset(p, x);
    return 1;
}
}
