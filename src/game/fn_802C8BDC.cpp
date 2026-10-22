extern "C" {
void fn_802D8A88(void*, float);
void fn_802D8ADC(void*, float);
void fn_802D8B20(void*, float);
}
extern "C" void fn_802C8BDC(char* o, float a, float b, float c)
{
    char* p = o + 0x4e4;
    unsigned i = 0;
    do {
        fn_802D8A88(p, a);
        i++;
        fn_802D8ADC(p, b);
        fn_802D8B20(p, c);
        p += 0x540;
    } while (i <= 11);
}
