extern "C" {
void* Sfx3DPlayer__GetVoice(float x, int, int);
void fn_802679F8(void* p, float x);
int fn_802642BC(float x, int pa3, int pa4) {
    void* p = Sfx3DPlayer__GetVoice(x, pa3, pa4);
    if (p == 0) return 0;
    fn_802679F8(p, x);
    return 1;
}
}
