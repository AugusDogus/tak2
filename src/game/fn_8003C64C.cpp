#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void Sphere__SetTexture(void*, int, int, int, int, int);   // create sprite layer
void Sphere__SetCornerColorRGBA8(void*, int, int, int, int, int);   // corner colour
void CMenuItem_SetPos(void*, float, float);
float GetScreenWidthF(void);                // screen width
float GetScreenHeightF(void);                // screen height
void fn_802D3198(void*, float);
void fn_802D31A0(void*, float);
void CMenuItem_Draw(void*);
void fn_802D3DB4(void*);
}

// Title state 0: a full-screen black quad (layer +0x204) shown for 30 frames.
extern "C" void fn_8003C64C(char* p) {
    char* q = p + 0x204;
    F(int, p, 0xee4) = 0;
    Sphere__SetTexture(q, F(int, p, 0xc), 0x12345678, 0, 1, 1);
    Sphere__SetCornerColorRGBA8(q, 0, 0, 0, 0, 0xff);
    Sphere__SetCornerColorRGBA8(q, 1, 0, 0, 0, 0xff);
    Sphere__SetCornerColorRGBA8(q, 2, 0, 0, 0, 0xff);
    Sphere__SetCornerColorRGBA8(q, 3, 0, 0, 0, 0xff);
    CMenuItem_SetPos(q, 0.0f, 0.0f);
    fn_802D3198(q, GetScreenWidthF());
    fn_802D31A0(q, GetScreenHeightF());
    CMenuItem_Draw(q);
    fn_802D3DB4(q);
    F(float, p, 0xee8) = 30.0f;
}
