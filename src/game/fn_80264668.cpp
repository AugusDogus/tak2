extern "C" {
void* ActorSfxPlayer__FindPlayingVoice(float x, int, int);
void Voice__SetVolume(void* p, float x);
int fn_80264668(int pa3, int pa4, float x) {
    void* p = ActorSfxPlayer__FindPlayingVoice(x, pa3, pa4);
    if (p == 0) return 0;
    Voice__SetVolume(p, x);
    return 1;
}
}
