extern "C" {
void DebugTextPager__RefreshTexture(void*);
void CMenuItem_Draw(void*);                // draw
}

// Draw the menu screen: base, list, and the layer at +0x1b8.
extern "C" void fn_8003E428(char* s) {
    DebugTextPager__RefreshTexture(s);
    CMenuItem_Draw(s + 0x10);
    CMenuItem_Draw(s + 0x1b8);
}
