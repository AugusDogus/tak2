extern "C" {
int fn_802B1C34(int);                    // render state entry value
float fn_802B1F78(int);                  // bits as float
void fn_802BB850(float, float);
void fn_802B20C0(int, int);              // set render state entry
}
// Render state 8 (far): apply with the current near value (state 7). The original records the
// value under state 7, not 8.
extern "C" void RenderState__SetState8(int v)
{
    float far = fn_802B1F78(v);
    fn_802BB850(fn_802B1F78(fn_802B1C34(7)), far);
    fn_802B20C0(7, v);
}
