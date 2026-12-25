extern "C" int OSGetSoundMode(void);
extern "C" int fn_8026181C(void)
{
    if (!OSGetSoundMode()) return 0;
    return 1;
}
