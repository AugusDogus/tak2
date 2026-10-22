extern "C" {
void fn_802B1C0C(int);
void fn_802B23FC(void);                  // mark all slots dirty
}
// Reset entries 0..30, then mark all channel slots dirty.
extern "C" void fn_802B1CE8(void)
{
    for (int i = 0; i <= 30; i++) fn_802B1C0C(i);
    fn_802B23FC();
}
