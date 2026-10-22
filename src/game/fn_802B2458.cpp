extern "C" {
int fn_802B2174(void);                   // channel count
void fn_802B22BC(int, int, int, int, int, int, int);
void fn_802B2184(int, int, int);
}
// Reset every channel: defaults, then slot 6 cleared.
extern "C" void fn_802B2458(void)
{
    for (int i = 0; i < fn_802B2174(); i++) {
        fn_802B22BC(i, 0, 0, 0, 0, 0, 0);
        fn_802B2184(i, 6, 0);
    }
}
