extern "C" {
int fn_802B1C34(int);                    // render state entry value
float fn_802B1F78(int);                  // bits as float
void fn_802BB850(float, float);
void fn_802B20C0(int, int);              // set render state entry
}
// Render state 7 (near): apply with the current far value (state 8).
extern "C" void RenderState__SetState7(int v)
{
    float far = fn_802B1F78(fn_802B1C34(8));
    fn_802BB850(fn_802B1F78(v), far);
    fn_802B20C0(7, v);
}
