extern "C" {
float fn_802B1F78(int);                  // bits as float
void fn_802B20C0(int, int);              // set render state entry
}
// Render state 0x19 (float value; the conversion result is unused).
extern "C" void fn_802BB908(int v)
{
    fn_802B1F78(v);
    fn_802B20C0(0x19, v);
}
