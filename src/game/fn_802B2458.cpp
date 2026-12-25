extern "C" {
int fn_802B2174(void);                   // channel count
void TextureStageState__SetupStage(int, int, int, int, int, int, int);
void TextureStageState__Change(int, int, int);
}
// Reset every channel: defaults, then slot 6 cleared.
extern "C" void TextureStageState__ResetAll(void)
{
    for (int i = 0; i < fn_802B2174(); i++) {
        TextureStageState__SetupStage(i, 0, 0, 0, 0, 0, 0);
        TextureStageState__Change(i, 6, 0);
    }
}
