extern "C" {
void fn_802D8A88(void*, float);
void fn_802D8ADC(void*, float);
void fn_802D8B20(void*, float);
}
extern "C" void fn_802CE048(char* o, float a, float b, float c)
{
    char* p = o + 0x2d14;
    fn_802D8A88(p, a);
    fn_802D8ADC(p, b);
    fn_802D8B20(p, c);
}
