// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int TextureAnim__SetFrame(void *, unsigned short);
void TextureAnim__Apply(void *);
extern S32 lbl_804058C8;
void *TextureAnim__Init(void *self, int a0, int a1, unsigned short a2, unsigned short a3) {
    float c = 0.0f;
    int g = lbl_804058C8;
    int neg1 = -1;
    int zero = 0;
    PORT_F(U16, self, 0x8) = a3;
    PORT_F(U16, self, 0xA) = a3;
    PORT_F(S16, self, 0xC) = (short)neg1;
    PORT_F(S32, self, 0x10) = a1;
    PORT_F(S32, self, 0x14) = a0;
    PORT_F(F32, self, 0x18) = c;
    PORT_F(F32, self, 0x1C) = c;
    PORT_F(F32, self, 0x20) = c;
    PORT_F(F32, self, 0x24) = c;
    PORT_F(F32, self, 0x28) = c;
    PORT_F(F32, self, 0x2C) = c;
    PORT_F(S16, self, 0xE) = (short)zero;
    if (g != 0) {
        PORT_F(S16, self, 0xE) = 2;
    }
    TextureAnim__SetFrame(self, a2);
    TextureAnim__Apply(self);
    return self;
}
}
