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
void CMenuItem_SetColor(void*, float, float, float, float);   // text colour
void CTextItem_SetText(void*, const char*);   // set text
}

// Title state 1: black screen with the copyright text, shown for 5.5 s.
extern "C" void fn_8003C794(char* p) {
    char* q = p + 0x204;
    char* t = p + 0x18;
    F(int, p, 0xee4) = 1;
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
    CMenuItem_SetColor(t, 1.0f, 1.0f, 1.0f, 1.0f);
    CTextItem_SetText(t,
        "\251 2004 Avalanche Software LC.  Developed by Avalanche Software.  Avalanche Software and "
        "its logo are trademarks of Avalanche Software LC.  \251 2004 Viacom International Inc.  "
        "All Rights Reserved.  Nickelodeon, Tak 2:  The Staff of Dreams and all related titles, logos "
        "and characters are trademarks of Viacom International Inc.  Uses Bink Video.  Copyright "
        "\251 1997-2004 by RAD Game Tools, Inc.  Exclusively published and licensed by THQ Inc.  "
        "THQ and the THQ logo are trademarks and/or registered trademarks of THQ Inc.  All rights "
        "reserved.  All other trademarks, logos and copyrights are the property of their respective "
        "owners. \n\n\nLICENSED BY NINTENDO");
    CMenuItem_Draw(t);
    F(float, p, 0xee8) = 5.5f;
}
