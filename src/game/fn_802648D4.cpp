extern "C" {
void* SfxPlayer__GetVoice(float x, int, int);
void Voice__SetVolume(void* p, float x);
int fn_802648D4(int pa3, int pa4, float x) {
    void* p = SfxPlayer__GetVoice(x, pa3, pa4);
    if (p == 0) return 0;
    Voice__SetVolume(p, x);
    return 1;
}
}
