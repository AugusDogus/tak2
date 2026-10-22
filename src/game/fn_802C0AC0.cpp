extern "C" {
int fn_802B24C4(int, int);               // slot value
void fn_802B24E0(int, int, int);         // set slot value
}
// Slot 1 handler: store the value (slot 0 is read but not used).
extern "C" void fn_802C0AC0(int i, int v)
{
    fn_802B24C4(i, 0);
    fn_802B24E0(i, 1, v);
}
