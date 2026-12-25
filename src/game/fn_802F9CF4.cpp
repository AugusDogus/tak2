extern "C" {
extern int lbl_804060F8;                 // debug overlay on
extern char lbl_803E749C[];
extern char lbl_803E748C[];
void fn_802BA2C4(int);                   // select matrix
void MatrixStack__Push(void);                  // push
void MatrixStack__Pop(void);                  // pop
void MatrixStack__LoadIdentity(void);                  // identity
void MatrixStack__Ortho(float, float, float, float, float, float);   // ortho
void RenderState__Change(int, int);              // set render state
void fn_802F915C(int, char*);
}
// Draw the two debug overlay layers in screen space.
extern "C" void fn_802F9CF4(void)
{
    if (!lbl_804060F8) return;
    fn_802BA2C4(0);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    MatrixStack__Ortho(0.0f, 1.0f, 1.0f, 0.0f, -1.0f, 1.0f);
    RenderState__Change(6, 0);
    RenderState__Change(5, 0);
    fn_802F915C(1, lbl_803E749C);
    fn_802F915C(0, lbl_803E748C);
    fn_802BA2C4(0);
    MatrixStack__Pop();
}
