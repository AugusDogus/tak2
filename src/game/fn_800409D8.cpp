extern "C" {
void fn_8003E428(char*);                // draw the menu screen
void CMenuItem_Draw(void*);                // draw
}

// Draw the main menu screen and its two extra layers.
extern "C" void fn_800409D8(char* s) {
    fn_8003E428(s);
    CMenuItem_Draw(s + 0x34cf0);
    CMenuItem_Draw(s + 0x3481c);
}
