extern "C" {
void* Sfx3DPlayer__GetVoice(float x, int, int);
void Voice3D__SetMinDistanceOffset(void* p, float x);
int fn_8026422C(int pa3, int pa4, float x) {
    void* p = Sfx3DPlayer__GetVoice(x, pa3, pa4);
    if (p == 0) return 0;
    Voice3D__SetMinDistanceOffset(p, x);
    return 1;
}
}
