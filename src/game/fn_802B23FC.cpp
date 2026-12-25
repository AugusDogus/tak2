extern "C" {
int fn_802B2174(void);                   // channel count
void TextureStageState__MarkDirty(int, int);              // mark slot dirty
}
// Mark every slot of every channel dirty.
extern "C" void fn_802B23FC(void)
{
    for (int i = 0; i < fn_802B2174(); i++)
        for (int j = 0; j <= 6; j++) TextureStageState__MarkDirty(i, j);
}
