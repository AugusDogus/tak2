extern "C" {
void* Sound__GetHandleVoice(void*);
int SfxPlayer__SetVoiceVolumeAndPitch(void*, void*, float, float);
}
// Set parameter h's pair (x, y) on its program.
extern "C" int Sound__SetHandleVolumeAndPitch(void* h, float x, float y)
{
    void* p = Sound__GetHandleVoice(h);
    if (!p) return 0;
    SfxPlayer__SetVoiceVolumeAndPitch(p, h, x, y);
    return 1;
}
