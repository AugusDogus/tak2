extern "C" {
int fn_802B2174(void);                   // channel count
void TextureStageState__Change(int, int, int);         // set slot
int fn_802B24C4(int, int);               // slot value
void TextureStageState__MarkDirty(int, int);              // mark slot dirty
}
// Set slots 0..5 of channel i; changing slot 1 forces slots 3..5 to be re-applied.
extern "C" void TextureStageState__SetupStage(int i, int s0, int s1, int s2, int s3, int s4, int s5)
{
    if (i >= fn_802B2174()) return;
    TextureStageState__Change(i, 0, s0);
    if (s1 != fn_802B24C4(i, 1)) {
        TextureStageState__MarkDirty(i, 3);
        TextureStageState__MarkDirty(i, 4);
        TextureStageState__MarkDirty(i, 5);
    }
    TextureStageState__Change(i, 1, s1);
    TextureStageState__Change(i, 3, s3);
    TextureStageState__Change(i, 4, s4);
    TextureStageState__Change(i, 2, s2);
    TextureStageState__Change(i, 5, s5);
}
