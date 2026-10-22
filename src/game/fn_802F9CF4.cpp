extern "C" {
extern int lbl_804060F8;                 // debug overlay on
extern char lbl_803E749C[];
extern char lbl_803E748C[];
void fn_802BA2C4(int);                   // select matrix
void fn_802BA170(void);                  // push
void fn_802BA254(void);                  // pop
void fn_802B96B4(void);                  // identity
void fn_802B9D70(float, float, float, float, float, float);   // ortho
void fn_802B1920(int, int);              // set render state
void fn_802F915C(int, char*);
}
// Draw the two debug overlay layers in screen space.
extern "C" void fn_802F9CF4(void)
{
    if (!lbl_804060F8) return;
    fn_802BA2C4(0);
    fn_802BA170();
    fn_802B96B4();
    fn_802B9D70(0.0f, 1.0f, 1.0f, 0.0f, -1.0f, 1.0f);
    fn_802B1920(6, 0);
    fn_802B1920(5, 0);
    fn_802F915C(1, lbl_803E749C);
    fn_802F915C(0, lbl_803E748C);
    fn_802BA2C4(0);
    fn_802BA254();
}
