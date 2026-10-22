extern "C" {
int fn_802B2174(void);                   // channel count
void fn_802B2184(int, int, int);         // set slot
int fn_802B24C4(int, int);               // slot value
void fn_802B23CC(int, int);              // mark slot dirty
}
// Set slots 0..5 of channel i; changing slot 1 forces slots 3..5 to be re-applied.
extern "C" void fn_802B22BC(int i, int s0, int s1, int s2, int s3, int s4, int s5)
{
    if (i >= fn_802B2174()) return;
    fn_802B2184(i, 0, s0);
    if (s1 != fn_802B24C4(i, 1)) {
        fn_802B23CC(i, 3);
        fn_802B23CC(i, 4);
        fn_802B23CC(i, 5);
    }
    fn_802B2184(i, 1, s1);
    fn_802B2184(i, 3, s3);
    fn_802B2184(i, 4, s4);
    fn_802B2184(i, 2, s2);
    fn_802B2184(i, 5, s5);
}
