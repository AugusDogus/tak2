extern "C" {
void EffectHandle__ClearFrontPriorityForGroup(int);
void EffectHandle__SetFrontPriorityForGroup(int);
void fn_8029EBE8(void);
}

extern "C" int fn_80057DDC(void) {
    EffectHandle__ClearFrontPriorityForGroup(1);
    EffectHandle__SetFrontPriorityForGroup(0);
    fn_8029EBE8();
    EffectHandle__SetFrontPriorityForGroup(1);
    EffectHandle__ClearFrontPriorityForGroup(0);
    return 1;
}
