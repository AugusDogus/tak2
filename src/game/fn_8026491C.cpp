extern "C" {
void* SfxPlayer__GetVoice(float x, int, int);
void fn_8026880C(void* p, float x);
int fn_8026491C(int pa3, int pa4, float x) {
    void* p = SfxPlayer__GetVoice(x, pa3, pa4);
    if (p == 0) return 0;
    fn_8026880C(p, x);
    return 1;
}
}
